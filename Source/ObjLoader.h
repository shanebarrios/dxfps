#pragma once

#include "DynArray.h"
#include "HashTable.h"
#include "RenderCommon.h"
#include "String.h"

struct MTLFile
{
    HashTable<StringID, Material> materials;
};

class ObjLoader
{
  public:
    bool32 LoadFromFile(StringView name);

    const char* GetErr() const { return mErrReason; }

    DynArray<Vertex> GetVertices() { return Move(mFinalVertices); }
    DynArray<u16> GetIndices() { return Move(mIndices); }
    DynArray<RenderMaterial*> GetMaterials() { return Move(mMaterials); }
    DynArray<Submesh> GetSubmeshes() { return Move(mSubmeshes); }

  private:
    bool32 HandleFace(StringView str);

    void AddFace(const Array<Vertex, 3>& vertices);

    bool32 LoadMTLFile(StringView objPath, StringView name);

  private:
    DynArray<Math::Float3> mVertices{};
    DynArray<Math::Float2> mUvs{};
    DynArray<Math::Float3> mNormals{};

    DynArray<Vertex> mFinalVertices{};
    DynArray<u16> mIndices{};
    DynArray<RenderMaterial*> mMaterials{};
    DynArray<Submesh> mSubmeshes{};

    HashTable<Vertex, u16> mVertexCache{};

    HashTable<StringID, MTLFile> mMTLFiles{};
    MTLFile* mCurMTL = nullptr;

    const char* mErrReason = nullptr;
};
