#include "Json.h"
#include "Core/File.h"
#include "Lib/Algorithm.h"
#include "Lib/Array.h"
#include "Lib/ScalarMath.h"

Json::Json(const Json& other) : mType{other.mType}
{
    switch (other.mType)
    {
    case Type::Bool: new (&mAsBool) bool{other.mAsBool}; break;
    case Type::Number: new (&mAsNumber) Number{other.mAsNumber}; break;
    case Type::String: new (&mAsString) String{other.mAsString}; break;
    case Type::Array: new (&mAsArray) Array{other.mAsArray}; break;
    case Type::Object: new (&mAsObject) Object{other.mAsObject}; break;
    default: break;
    }
}

Json::Json(Json&& other) : mType{other.mType}
{
    switch (other.mType)
    {
    case Type::Bool: new (&mAsBool) bool{other.mAsBool}; break;
    case Type::Number: new (&mAsNumber) Number{other.mAsNumber}; break;
    case Type::String: new (&mAsString) String{Move(other.mAsString)}; break;
    case Type::Array: new (&mAsArray) Array{Move(other.mAsArray)}; break;
    case Type::Object: new (&mAsObject) Object{Move(other.mAsObject)}; break;
    default: break;
    }
}

Json& Json::operator=(const Json& other)
{
    if (&other != this)
    {
        Destroy();
        mType = other.mType;
        new (this) Json{other};
    }
    return *this;
}

Json& Json::operator=(Json&& other)
{
    if (&other != this)
    {
        Destroy();
        mType = other.mType;
        new (this) Json{Move(other)};
    }
    return *this;
}

Json::~Json()
{
    Destroy();
}

void Json::Destroy()
{
    switch (mType)
    {
    case Type::String: mAsString.~String(); break;
    case Type::Array: mAsArray.~Array(); break;
    case Type::Object: mAsObject.~Object(); break;
    default: break;
    }
    mType = Type::Null;
}

static void SkipWhiteSpace(StringView& str)
{
    static constexpr Array<char, 6> whitespaces = {' ',  '\f', '\n',
                                                   '\r', '\t', '\v'};
    for (usize i = 0; i < str.Size(); i++)
    {
        if (Find(whitespaces.begin(), whitespaces.end(), str[i]) ==
            whitespaces.end())
        {
            str = str.Substr(i);
            return;
        }
    }
    str = {};
}

static StringView ConsumeSubstr(StringView& str, usize len)
{
    const StringView ret = str.Substr(0, len);
    str = str.Substr(len);
    return ret;
}

static char ConsumeChar(StringView& str)
{
    if (str.Size() == 0)
        return '\0';
    const char ret = str[0];
    str = str.Substr(1);
    return ret;
}

static char PeekChar(const StringView& str)
{
    if (str.Size() == 0)
        return '\0';
    return str[0];
}

static Optional<nullptr_t> ParseNull(StringView& str)
{
    if (ConsumeSubstr(str, 4) != "null")
        return {};
    return nullptr;
}

static Optional<bool> ParseBool(StringView& str)
{
    if (str.Substr(0, 4) == "true")
    {
        ConsumeSubstr(str, 4);
        return true;
    }
    if (str.Substr(0, 5) == "false")
    {
        ConsumeSubstr(str, 5);
        return false;
    }

    return {};
}

static Optional<i64> ParseDigits(StringView& str, int* outCount)
{
    char c = ConsumeChar(str);
    i64 ret = c - '0';
    if (!IsDigit(c))
        return {};
    int count = 1;
    while (IsDigit(c = PeekChar(str)))
    {
        ret = ret * 10 + c - '0';
        count++;
        ConsumeChar(str);
    }
    if (outCount)
        *outCount = count;
    return ret;
}

static Optional<i64> ParseInt(StringView& str)
{
    i64 sign = 1;
    if (PeekChar(str) == '-')
    {
        ConsumeChar(str);
        sign = -1;
    }
    char c = PeekChar(str);
    if (c == '0')
    {
        ConsumeChar(str);
        return 0;
    }
    else if (IsDigit(c))
    {
        const i64 digits = *ParseDigits(str, nullptr);
        return digits * sign;
    }
    else
    {
        return {};
    }
}

static Optional<i64> ParseFraction(StringView& str, int* outCount)
{
    if (PeekChar(str) == '.')
    {
        ConsumeChar(str);
        const Optional<i64> digits = ParseDigits(str, outCount);
        return digits;
    }
    return 0;
}

static Optional<i64> ParseExponent(StringView& str)
{
    if (PeekChar(str) == 'E' || PeekChar(str) == 'e')
    {
        ConsumeChar(str);
        i64 sign = 1;
        if (char c = ConsumeChar(str); c == '-')
        {
            sign = -1;
        }
        else if (c != '+')
        {
            return {};
        }
        const Optional<i64> digits = ParseDigits(str, nullptr);
        if (!digits)
            return {};
        return sign * (*digits);
    }
    return 0;
}

static Optional<Json::Number> ParseNumber(StringView& str)
{
    int fracLen = 0;
    const Optional<i64> integer = ParseInt(str);
    const Optional<i64> fraction = ParseFraction(str, &fracLen);
    const Optional<i64> exponent = ParseExponent(str);
    if (!integer || !fraction || !exponent)
        return {};
    i64 div = 1;
    for (int i = 0; i < fracLen; i++)
        div *= 10;
    auto ret = static_cast<Json::Number>(*integer);
    if (*integer < 0)
    {
        ret -= static_cast<Json::Number>(*fraction) /
               static_cast<Json::Number>(div);
    }
    else
    {
        ret += static_cast<Json::Number>(*fraction) /
               static_cast<Json::Number>(div);
    }
    ret *= Math::Pow(static_cast<Json::Number>(10),
                     static_cast<Json::Number>(*exponent));
    return ret;
}

static Optional<String> ParseString(StringView& str)
{
    ConsumeChar(str); // Ignore beginning '"'
    char c;
    String ret;
    while ((c = ConsumeChar(str)) != '\0')
    {
        if (c == '\\')
        {
            switch (ConsumeChar(str))
            {
            case '"': ret.Append('"'); break;
            case '\\': ret.Append('\\'); break;
            case '/': ret.Append('/'); break;
            case 'b': ret.Append('\b'); break;
            case 'f': ret.Append('\f'); break;
            case 'n': ret.Append('\n'); break;
            case 'r': ret.Append('\r'); break;
            case 't': ret.Append('\t'); break;
            case 'u': {
                u8 bits = 0;
                // This is some ugly code that the compiler will SURELY
                // optimize... right?
                for (int j = 0; j < 4; j++)
                {
                    c = ConsumeChar(str);
                    const bool32 isDigit = IsDigit(c);
                    const bool32 isHexLower = c >= 'a' && c <= 'f';
                    const bool32 isHexUpper = c >= 'A' && c <= 'F';
                    u8 fourBit = 0;
                    if (isDigit)
                        fourBit = c - '0';
                    else if (isHexLower)
                        fourBit = c - 'a' + 10;
                    else if (isHexUpper)
                        fourBit = c - 'A' + 10;
                    else
                        return {};
                    if (j % 2 == 0)
                    {
                        bits = fourBit << 4;
                    }
                    else
                    {
                        bits |= fourBit;
                        ret.Append(static_cast<char>(bits));
                    }
                }
            }
            break;
            default: return {};
            }
        }
        else if (c == '"')
        {
            return ret;
        }
        else
        {
            ret.Append(c);
        }
    }
    // No closing quote
    return {};
}

static Optional<Json> ParseValue(StringView& str);

static Optional<Json> ParseElement(StringView& str)
{
    SkipWhiteSpace(str);
    Optional<Json> ret = ParseValue(str);
    SkipWhiteSpace(str);
    return Move(ret);
}

static Optional<Json::Array> ParseElements(StringView& str)
{
    Json::Array ret{};
    while (true)
    {
        Optional<Json> value = ParseElement(str);
        if (!value)
            return {};
        ret.Append(Move(*value));

        if (PeekChar(str) == ',')
            ConsumeChar(str);
        else
            break;
    }
    return ret;
}

static Optional<Json::Object> ParseMembers(StringView& str)
{
    Json::Object ret{};
    while (true)
    {
        SkipWhiteSpace(str);
        Optional<String> string = ParseString(str);
        if (!string)
            return {};
        SkipWhiteSpace(str);
        if (ConsumeChar(str) != ':')
            return {};
        Optional<Json> element = ParseElement(str);
        if (!element)
            return {};
        ret.Insert(Move(*string), Move(*element));
        if (PeekChar(str) == ',')
            ConsumeChar(str);
        else
            break;
    }
    return ret;
}

static Optional<Json::Array> ParseArray(StringView& str)
{
    ConsumeChar(str);
    SkipWhiteSpace(str);
    if (PeekChar(str) == ']')
    {
        ConsumeChar(str);
        return Json::Array{};
    }
    Optional<Json::Array> arr = ParseElements(str);
    if (ConsumeChar(str) != ']')
        return {};
    return Move(*arr);
}

static Optional<Json::Object> ParseObject(StringView& str)
{
    ConsumeChar(str);
    SkipWhiteSpace(str);
    if (PeekChar(str) == '}')
    {
        ConsumeChar(str);
        return Json::Object{};
    }
    Optional<Json::Object> members = ParseMembers(str);
    if (ConsumeChar(str) != '}')
        return {};
    return Move(*members);
}

static Optional<Json> ParseValue(StringView& str)
{
    auto unwrap = [](auto&& val) -> Optional<Json> {
        if (val)
            return Json{Move(*val)};
        else
            return {};
    };
    switch (PeekChar(str))
    {
    case 'n': return unwrap(ParseNull(str)); break;
    case 't':
    case 'f': return unwrap(ParseBool(str));
    case '"': return unwrap(ParseString(str));
    case '[': return unwrap(ParseArray(str));
    case '{': return unwrap(ParseObject(str));
    default: return unwrap(ParseNumber(str));
    }
}

Optional<Json> Json::ParseStr(StringView str)
{
    SkipWhiteSpace(str);
    Optional<Json> val = ParseValue(str);
    SkipWhiteSpace(str);
    if (str.Size() != 0)
        return {};
    return val;
}

Optional<Json> Json::ParseFromFile(StringView path)
{
    DynArray<char> mem{};
    File* file = gFileSystem.OpenFileRead(path);
    if (!file)
        return {};

    mem.Resize(file->GetSize());
    const int read = file->Read(mem.Data(), mem.Size());
    gFileSystem.Close(file);
    if (read < static_cast<int>(mem.Size()))
    {
        return {};
    }
    StringView str{mem.Data(), mem.Size()};
    return ParseStr(str);
}
