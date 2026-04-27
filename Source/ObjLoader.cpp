#include "ObjLoader.h"

#include "File.h"
#include "String.h"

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

bool32 ObjLoader::LoadFromFile(StringView name)
{
    const ArenaScope scope{gScratchAllocator};
    BufferedInFile file{name.Data(), scope.GetArena()};

    if (!file)
    {
        mErrReason = "Failed to open file";
        return false;
    }

    DynArray<char> lineBuf{};

    while (file.GetLine(lineBuf))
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
                mVertices.Append({x / w, y / w, z / w});
            }
            else
            {
                mVertices.Append({x, y, z});
            }
        }
        else if (type == "vt")
        {
            mUvs.Append({ConsumeFloat(line), ConsumeFloat(line)});
        }

        else if (type == "vn")
        {
            mNormals.Append(
                {ConsumeFloat(line), ConsumeFloat(line), ConsumeFloat(line)});
        }
        else if (type == "f")
        {
            if (!HandleFace(line))
                return false;
        }
        else if (type == "mtllib")
        {
            const StringView matFile = line;
            // if (!LoadMTLFile(name, matFile))
            //     return false;
        }
    }
    mMaterials.Append(RenderMaterial{.specular = {1.0f, 0.0f, 0.0f},
                                     .diffuse = {1.0f, 0.0f, 0.0f},
                                     .ambient = {0.2f, 0.0f, 0.0f},
                                     .shininess = 32,
                                     .index = 0});

    return true;
}

bool32 ObjLoader::HandleFace(StringView str)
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
            mErrReason = "Missing vertex index";
            return false;
        }
        if (vertInd > static_cast<int>(mVertices.Size()) ||
            texInd > static_cast<int>(mUvs.Size()) ||
            normInd > static_cast<int>(mNormals.Size()))
        {
            mErrReason = "Invalid face index";
            return false;
        }

        const Math::Float2 uv = texInd ? mUvs[texInd - 1] : Math::Float2{};

        const Vertex vertex{.pos = mVertices[vertInd - 1],
                            .uvX = uv.x,
                            .normal = normInd ? mNormals[normInd - 1]
                                              : Math::Float3{},
                            .uvY = uv.y};

        faceVertices.Append(vertex);
    }

    if (faceVertices.Size() < 3 || !ConsumeWord(str, ' ').Empty())
    {
        mErrReason = "Invalid index count (must be 3 <= n <= 4)";
        return false;
    }

    AddFace({faceVertices[0], faceVertices[1], faceVertices[2]});
    if (faceVertices.Size() == 4)
    {
        AddFace({faceVertices[0], faceVertices[2], faceVertices[3]});
    }

    return true;
}

void ObjLoader::AddFace(const Array<Vertex, 3>& vertices)
{
    for (const Vertex& v : vertices)
    {
        auto [it, inserted] =
            mVertexCache.TryEmplace(v, static_cast<u16>(mFinalVertices.Size()));
        if (!inserted)
        {
            mIndices.Append(it->second);
        }
        else
        {
            mIndices.Append(static_cast<u16>(mFinalVertices.Size()));
            mFinalVertices.Append(v);
        }
    }
}

bool32 ObjLoader::LoadMTLFile(StringView objPath, StringView name)
{
    const StringID nameID = ToStringID(name);
    auto [it, inserted] = mMTLFiles.TryEmplace(nameID, MTLFile{});
    mCurMTL = &it->second;

    if (!inserted)
    {
        mCurMTL = &it->second;
        return true;
    }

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

    std::memcpy(path, objPath.Data(), i + 1);
    std::memcpy(path + i + 1, name.Data(), name.Size());
    path[pathSize] = '\0';

    const ArenaScope scope{gScratchAllocator};

    BufferedInFile file{path, scope.GetArena()};

    DynArray<char> lineBuf{};

    Material* curMat = nullptr;

    while (file.GetLine(lineBuf))
    {
        StringView line{lineBuf.Data(), lineBuf.Size()};

        const StringView type = ConsumeWord(line, ' ');
        if (type == "newmtl")
        {
            const StringView matName = line;
            auto [materialIt, _] =
                mCurMTL->materials.Insert(ToStringID(matName), Material{});
            curMat = &materialIt->second;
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
    }
    return true;
}
