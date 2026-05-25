#if 0
#include "ObjLoader.h"

#include "Core/File.h"
#include "Core/Memory.h"
#include "Lib/String.h"

namespace Obj
{
static StringView sErrReason = {};

using VertexCache = HashTable<Vertex, u16>;

struct VertexAttribs
{
    DynArray<Float3> vertices;
    DynArray<Float3> normals;
    DynArray<Float2> uvs;
};

struct MTLFile
{
    HashTable<StringID, MaterialID> materials;
};

template <typename T> static StringView ConsumeWord(StringView& str, T search)
{
    const usize pos = str.Find(search);
    StringView ret = str.Substr(0, pos);

    if (pos == StringView::Npos)
    {
        str.RemovePrefix(str.Size());
    }
    else
    {
        str.RemovePrefix(pos + 1);
    }

    return ret;
}

static float ConsumeFloat(StringView& str)
{
    const StringView element = ConsumeWord(str, ' ');
    return StrConv<float>(element);
}

static int ConsumeInt(StringView& str)
{
    const StringView element = ConsumeWord(str, '/');
    return StrConv<int>(element);
}

static void AddFace(Model& model, VertexCache& vertexCache,
                    const Array<Vertex, 3>& vertices)
{
    for (const Vertex& v : vertices)
    {
        auto [it, inserted] =
            vertexCache.TryEmplace(v, static_cast<u16>(model.vertices.Size()));
        if (!inserted)
        {
            model.indices.Append(it->second);
        }
        else
        {
            model.indices.Append(static_cast<u16>(model.vertices.Size()));
            model.vertices.Append(v);
        }
    }
}

static bool32 HandleFace(Model& model, VertexCache& vertexCache, StringView str,
                         VertexAttribs& attribs)
{
    StaticArr<Vertex, 4> faceVertices;
    while (faceVertices.Size() < faceVertices.Capacity())
    {
        StringView indicesStr = ConsumeWord(str, ' ');
        if (indicesStr.Empty())
            break;

        const int vertInd = ConsumeInt(indicesStr);
        const int texInd = ConsumeInt(indicesStr);
        const int normInd = ConsumeInt(indicesStr);

        if (!vertInd)
        {
            sErrReason = "Missing vertex index";
            return false;
        }
        if (vertInd > static_cast<int>(attribs.vertices.Size()) ||
            texInd > static_cast<int>(attribs.uvs.Size()) ||
            normInd > static_cast<int>(attribs.normals.Size()))
        {
            sErrReason = "Invalid face index";
            return false;
        }

        const Float2 uv = texInd ? attribs.uvs[texInd - 1] : Float2{};

        const Vertex vertex{.pos = attribs.vertices[vertInd - 1],
                            .uvX = uv.x,
                            .normal = normInd ? attribs.normals[normInd - 1]
                                              : Float3{},
                            .uvY = uv.y};

        faceVertices.Append(vertex);
    }

    if (faceVertices.Size() < 3 || !ConsumeWord(str, ' ').Empty())
    {
        sErrReason = "Invalid index count (must be 3 <= n <= 4)";
        return false;
    }

    AddFace(model, vertexCache,
            {faceVertices[0], faceVertices[1], faceVertices[2]});
    if (faceVertices.Size() == 4)
    {
        AddFace(model, vertexCache,
                {faceVertices[0], faceVertices[2], faceVertices[3]});
    }

    return true;
}

static Optional<MTLFile> LoadMTLFile(DynArray<Material>& materials,
                                     StringView objPath, StringView name)
{
    // TODO: Replace this with some directory helper class/functions later
    usize i;
    for (i = objPath.Size() - 1; i-- > 0;)
    {
        if (objPath[i] == '/' || objPath[i] == '\\')
        {
            break;
        }
    }
    char path[256];
    const usize pathSize = i + name.Size() + 1;
    ASSERT(pathSize < 256);

    memcpy(path, objPath.Data(), i + 1);
    memcpy(path + i + 1, name.Data(), name.Size());
    path[pathSize] = '\0';

    File* file = gFileSystem.OpenFileRead(path);
    if (!file)
    {
        sErrReason = "Could not open MTL file";
        return {};
    }

    String lineBuf{};
    Material* curMat = nullptr;
    MTLFile mtlFile{};

    while (file->GetLine(lineBuf))
    {
        StringView line{lineBuf.Data(), lineBuf.Size()};

        const StringView type = ConsumeWord(line, ' ');
        if (type == "newmtl")
        {
            const StringView matName = line;
            const auto matID = static_cast<MaterialID>(materials.Size());
            const StringID matNameHashed = ToStringID(matName);
            mtlFile.materials.Insert(matNameHashed, matID);
            materials.Append({.name = matNameHashed, .dissolve = 1.0f});
            curMat = &materials.Back();
        }
        else if (type == "Ka")
        {
            curMat->ambient = {ConsumeFloat(line), ConsumeFloat(line),
                               ConsumeFloat(line)};
        }
        else if (type == "Kd")
        {
            curMat->diffuse = {ConsumeFloat(line), ConsumeFloat(line),
                               ConsumeFloat(line)};
        }
        else if (type == "Ks")
        {
            curMat->specular = {ConsumeFloat(line), ConsumeFloat(line),
                                ConsumeFloat(line)};
        }
        else if (type == "Ns")
        {
            curMat->shininess = ConsumeFloat(line);
        }
        else if (type == "d")
        {
            curMat->dissolve = ConsumeFloat(line);
        }
        else if (type == "map_Ka")
        {
            curMat->ambientMap = ToStringID(line);
        }
        else if (type == "map_Kd")
        {
            curMat->diffuseMap = ToStringID(line);
        }
        else if (type == "map_Ks")
        {
            curMat->specularMap = ToStringID(line);
        }
        else if (type == "map_Ns")
        {
            curMat->shininessMap = ToStringID(line);
        }
    }

    gFileSystem.Close(file);
    return mtlFile;
}

Optional<Model> Load(StringView path)
{
    File* file = gFileSystem.OpenFileRead(path);
    if (!file)
    {
        return {};
    }

    Model model{};
    VertexCache vertexCache{};
    VertexAttribs attribs{};

    String lineBuf{};
    HashTable<StringID, MTLFile> mtlFiles{};
    MTLFile* curMtlFile = nullptr;
    MaterialID curMat = 0;
    u32 curSubmeshBegin = 0;

    // Default material
    model.materials.Append({});

    while (file->GetLine(lineBuf))
    {
        StringView line{lineBuf.Data(), lineBuf.Size()};
        const StringView type = ConsumeWord(line, ' ');

        if (type == "#")
        {
            continue;
        }
        else if (type == "v")
        {
            const float x = ConsumeFloat(line);
            const float y = ConsumeFloat(line);
            const float z = ConsumeFloat(line);
            const float w = ConsumeFloat(line);
            if (w != 0.0f)
            {
                attribs.vertices.Append({x / w, y / w, z / w});
            }
            else
            {
                attribs.vertices.Append({x, y, z});
            }
        }
        else if (type == "vt")
        {
            attribs.uvs.Append({ConsumeFloat(line), ConsumeFloat(line)});
        }

        else if (type == "vn")
        {
            attribs.normals.Append(
                {ConsumeFloat(line), ConsumeFloat(line), ConsumeFloat(line)});
        }
        else if (type == "f")
        {
            if (!HandleFace(model, vertexCache, line, attribs))
            {
                gFileSystem.Close(file);
                return {};
            }
        }
        else if (type == "mtllib")
        {
            const StringView matFile = line;
            const StringID sid = ToStringID(matFile);

            if (auto it = mtlFiles.Find(sid); it == mtlFiles.end())
            {
                const auto mtlFile =
                    LoadMTLFile(model.materials, path, matFile);
                if (!mtlFile)
                {
                    gFileSystem.Close(file);
                    return {};
                }
                auto [insertIt, _] = mtlFiles.Insert(sid, Move(*mtlFile));
                curMtlFile = &insertIt->second;
            }
            else
            {
                curMtlFile = &it->second;
            }
        }
        else if (type == "usemtl")
        {
            const StringView matName = line;
            const StringID sid = ToStringID(matName);

            if (curMtlFile == nullptr)
            {
                sErrReason = "MTL file was never specified";
                gFileSystem.Close(file);
                return {};
            }

            auto it = curMtlFile->materials.Find(sid);
            if (it == curMtlFile->materials.end())
            {
                sErrReason = "Could not find material in MTL file";
                gFileSystem.Close(file);
                return {};
            }

            if (curMat != 0)
            {
                model.submeshes.Append(
                    {.indexBegin = curSubmeshBegin,
                     .indexCount = static_cast<u32>(model.indices.Size() -
                                                    curSubmeshBegin),
                     .materialIndex = curMat});
            }

            curMat = it->second;
        }
    }

    model.submeshes.Append(
        {.indexBegin = curSubmeshBegin,
         .indexCount = static_cast<u32>(model.indices.Size() - curSubmeshBegin),
         .materialIndex = curMat});
    gFileSystem.Close(file);
    return model;
}

StringView GetErrReason()
{
    return sErrReason;
}

} // namespace Obj
#endif
