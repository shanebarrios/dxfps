#include "Lib/String.h"
#include "Lib/Utility.h"

template <size_t N> struct FixedString
{
    char data[N];

    consteval FixedString(const char (&str)[N])
    {
        for (size_t i = 0; i < N; i++)
            data[i] = str[i];
    }

    consteval size_t Size() const { return N; }

    consteval size_t PlaceholderCount() const
    {
        size_t count = 0;
        for (size_t i = 0; i < N - 1; i++)
        {
            if (data[i] == '{' && data[i + 1] == '}')
                count++;
        }
        return count;
    }
};

namespace detail
{
template <FixedString Fmt, size_t Pos> consteval size_t NextPlaceholder()
{
    static_assert(Fmt.PlaceholderCount() > 0);

    size_t i = Pos;
    while (Fmt.data[i] != '{' || Fmt.data[i + 1] != '}')
        i++;
    return i;
}

constexpr char* WriteCStr(char* buf, char* end, const char* str)
{
    while (*str)
    {
        if (buf >= end)
            return buf;
        *buf++ = *str++;
    }
    return buf;
}

constexpr char* WriteCStr(char* buf, char* end, const char* str, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        if (buf >= end)
            return buf;
        *buf++ = *str++;
    }
    return buf;
}

constexpr char* WriteInt(char* buf, char* end, int64_t n)
{
    if (n < 0)
    {
        if (buf >= end)
            return buf;
        *buf++ = '-';
        n = -n;
    }

    char tmp[20];
    int count = 0;

    if (n == 0)
    {
        tmp[count++] = '0';
    }

    while (n > 0)
    {
        tmp[count++] = n % 10 + '0';
        n /= 10;
    }

    while (count > 0)
    {
        if (buf >= end)
            return buf;
        *buf++ = tmp[--count];
    }

    return buf;
}

constexpr char* WriteFloat(char* buf, char* end, float n, int digits)
{
    if (Math::IsNaN(n))
        return WriteCStr(buf, end, "nan");

    if (n < 0)
    {
        if (buf >= end)
            return buf;
        *buf++ = '-';
        n = -n;
    }

    if (Math::IsInf(n))
        return WriteCStr(buf, end, "inf");

    float rounding = 0.5f;
    for (int i = 0; i < digits; i++)
        rounding *= 0.1f;
    n += rounding;

    const uint64_t intPart = static_cast<uint64_t>(n);
    float decimalPart = n - intPart;

    buf = WriteInt(buf, end, intPart);

    if (buf >= end)
        return buf;

    if (digits > 0)
        *buf++ = '.';

    for (int i = 0; i < digits; i++)
    {
        decimalPart *= 10.0f;
        uint64_t digit = static_cast<uint64_t>(decimalPart);
        if (buf >= end)
            return buf;
        *buf++ = static_cast<char>('0' + digit);
        decimalPart -= digit;
    }
    return buf;
}

template <typename T>
    requires(IsIntegralV<T> && !IsSameV<T, bool>)
constexpr char* WriteTo(char* buf, char* end, T t)
{
    return WriteInt(buf, end, static_cast<int64_t>(t));
}

template <typename T>
    requires(IsFloatingPointV<T>)
constexpr char* WriteTo(char* buf, char* end, T t)
{
    return WriteFloat(buf, end, static_cast<float>(t), 6);
}

constexpr char* WriteTo(char* buf, char* end, bool b)
{
    return WriteCStr(buf, end, b ? "true" : "false");
}

constexpr char* WriteTo(char* buf, char* end, const char* cstr)
{
    return WriteCStr(buf, end, cstr);
}

inline char* WriteTo(char* buf, char* end, const String& str)
{
    return WriteCStr(buf, end, str.CStr(), str.Size());
}

constexpr char* WriteTo(char* buf, char* end, StringView str)
{
    return WriteCStr(buf, end, str.Data(), str.Size());
}

template <FixedString Fmt, size_t Pos>
constexpr char* FormatImpl(char* buf, char* end)
{
    for (size_t i = Pos; i + 1 < Fmt.Size(); i++)
    {
        if (buf >= end)
            return buf;
        *buf++ = Fmt.data[i];
    }
    return buf;
}

template <FixedString Fmt, size_t Pos, typename First, typename... Rest>
constexpr char* FormatImpl(char* buf, char* end, First&& first, Rest&&... rest)
{
    constexpr size_t next = NextPlaceholder<Fmt, Pos>();
    for (size_t i = Pos; i < next; i++)
    {
        if (buf >= end)
            return buf;
        *buf++ = Fmt.data[i];
    }

    buf = WriteTo(buf, end, Forward<First>(first));
    return FormatImpl<Fmt, next + 2>(buf, end, Forward<Rest>(rest)...);
}

} // namespace detail
template <FixedString Fmt, typename... Args>
constexpr size_t FormatTo(char* buf, size_t bufSize, Args&&... args)
{
    static_assert(Fmt.PlaceholderCount() == sizeof...(args));

    char* end =
        detail::FormatImpl<Fmt, 0>(buf, buf + bufSize, Forward<Args>(args)...);
    *end = '\0';

    return end - buf;
}
