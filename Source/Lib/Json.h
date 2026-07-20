#pragma once

#include "Lib/DynArray.h"
#include "Lib/HashTable.h"
#include "Lib/String.h"
#include "Lib/Utility.h"

class Json
{
  public:
    using Number = double;
    using Array = DynArray<Json>;
    using Object = HashTable<String, Json>;

    static Optional<Json> ParseStr(StringView str);
    static Optional<Json> ParseFromFile(StringView path);

    Json() : mType{Type::Null} { new (&mAsNull) nullptr_t{nullptr}; }
    Json(bool b) : mType{Type::Bool} { new (&mAsBool) bool{b}; }
    Json(Number num) : mType{Type::Number} { new (&mAsNumber) Number{num}; }
    Json(const String& str) : mType{Type::String}
    {
        new (&mAsString) String{str};
    }
    Json(String&& str) : mType{Type::String}
    {
        new (&mAsString) String{Move(str)};
    }
    Json(const Array& arr) : mType{Type::Array} { new (&mAsArray) Array{arr}; }
    Json(Array&& arr) : mType{Type::Array}
    {
        new (&mAsArray) Array{std::move(arr)};
    }
    Json(const Object& obj) : mType{Type::Object}
    {
        new (&mAsObject) Object{obj};
    }
    Json(Object&& obj) : mType{Type::Object}
    {
        new (&mAsObject) Object{Move(obj)};
    }
    Json(const Json& other);
    Json(Json&& other);

    ~Json();

    Json& operator=(const Json& other);
    Json& operator=(Json&& other);

    explicit operator bool() const { return mType != Type::Null; }
    bool operator!() const { return mType == Type::Null; }

    const bool* AsBool() const
    {
        return mType == Type::Bool ? &mAsBool : nullptr;
    }
    bool* AsBool() { return mType == Type::Bool ? &mAsBool : nullptr; }
    const Number* AsNumber() const
    {
        return mType == Type::Number ? &mAsNumber : nullptr;
    }
    Number* AsNumber() { return mType == Type::Number ? &mAsNumber : nullptr; }
    const String* AsString() const
    {
        return mType == Type::String ? &mAsString : nullptr;
    }
    String* AsString() { return mType == Type::String ? &mAsString : nullptr; }
    const Array* AsArray() const
    {
        return mType == Type::Array ? &mAsArray : nullptr;
    }
    Array* AsArray() { return mType == Type::Array ? &mAsArray : nullptr; }
    const Object* AsObject() const
    {
        return mType == Type::Object ? &mAsObject : nullptr;
    }
    Object* AsObject() { return mType == Type::Object ? &mAsObject : nullptr; }

    template <typename T> const T* Lookup(const String& key) const
    {
        const Json::Object* obj = AsObject();
        if (!obj)
            return nullptr;
        if (auto it = obj->Find(key); it != obj->end())
        {
            return it->second.As<T>();
        }
        return nullptr;
    }

    template <typename T> T* As() = delete;
    template <typename T> const T* As() const = delete;

    template <> bool* As() { return AsBool(); }
    template <> Number* As() { return AsNumber(); }
    template <> String* As() { return AsString(); }
    template <> Array* As() { return AsArray(); }
    template <> Object* As() { return AsObject(); }
    template <> Json* As() { return this; }

    template <> const bool* As() const { return AsBool(); }
    template <> const Number* As() const { return AsNumber(); }
    template <> const String* As() const { return AsString(); }
    template <> const Array* As() const { return AsArray(); }
    template <> const Object* As() const { return AsObject(); }
    template <> const Json* As() const { return this; }

    template <typename F> auto Visit(F&& f)
    {
        switch (mType)
        {
        case Type::Null: return f(mAsNull);
        case Type::Bool: return f(mAsBool);
        case Type::Number: return f(mAsNumber);
        case Type::String: return f(mAsString);
        case Type::Array: return f(mAsArray);
        case Type::Object: return f(mAsObject);
        }
    }

    void Destroy();

  private:
    enum class Type
    {
        Null,
        Bool,
        Number,
        String,
        Array,
        Object
    };

    union {
        nullptr_t mAsNull;
        bool mAsBool;
        Number mAsNumber;
        String mAsString;
        Array mAsArray;
        Object mAsObject;
    };

    Type mType;
};
