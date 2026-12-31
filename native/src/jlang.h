// Java semantics the translated game code relies on: checked arrays that throw like Java's
// (the game catches those exceptions in places), UTF-16 strings, and byte streams.
#pragma once
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <memory>
#include <string>
#include <vector>

typedef int8_t jbyte;
typedef int16_t jshort;
typedef int64_t jlong;
typedef wchar_t jchar;     // 16-bit on Windows, like Java's char
typedef uint8_t jbool;     // boolean[] element

struct JavaException {
    const char* what;
};

template <class T>
class Arr {
    std::shared_ptr<std::vector<T>> v;

public:
    Arr() {}
    Arr(std::nullptr_t) {}
    explicit Arr(int n) {
        if (n < 0) throw JavaException{"NegativeArraySizeException"};
        v = std::make_shared<std::vector<T>>(n);
    }
    Arr(std::initializer_list<T> l) : v(std::make_shared<std::vector<T>>(l)) {}

    T& operator[](int i) const {
        if (!v) throw JavaException{"NullPointerException"};
        if ((unsigned)i >= v->size()) throw JavaException{"ArrayIndexOutOfBoundsException"};
        return (*v)[i];
    }
    int length() const {
        if (!v) throw JavaException{"NullPointerException"};
        return (int)v->size();
    }
    T* data() const { return v->data(); }
    bool operator==(std::nullptr_t) const { return !v; }
    bool operator!=(std::nullptr_t) const { return (bool)v; }
    bool operator==(const Arr& o) const { return v == o.v; }
};

template <class T>
void arraycopy(const Arr<T>& src, int sp, const Arr<T>& dst, int dp, int n) {
    if (n < 0 || sp < 0 || dp < 0 || sp + n > src.length() || dp + n > dst.length())
        throw JavaException{"ArrayIndexOutOfBoundsException"};
    if (n > 0) memmove(dst.data() + dp, src.data() + sp, n * sizeof(T));
}

typedef std::wstring String;

inline String valueOf(int v) { return std::to_wstring(v); }
inline int indexOf(const String& s, const String& sub) {
    size_t p = s.find(sub);
    return p == String::npos ? -1 : (int)p;
}
inline String substring(const String& s, int a) {
    if (a < 0 || a > (int)s.size()) throw JavaException{"StringIndexOutOfBoundsException"};
    return s.substr(a);
}
inline String substring(const String& s, int a, int b) {
    if (a < 0 || b > (int)s.size() || a > b) throw JavaException{"StringIndexOutOfBoundsException"};
    return s.substr(a, b - a);
}
inline Arr<jchar> toCharArray(const String& s) {
    Arr<jchar> a((int)s.size());
    if (!s.empty()) memcpy(a.data(), s.data(), s.size() * sizeof(jchar));
    return a;
}

// ---- streams ----

class InputStream {
public:
    virtual ~InputStream() {}
    virtual int read() = 0;
    virtual int read(const Arr<jbyte>& b) {
        int n = b.length(), i = 0;
        if (n == 0) return 0;
        for (; i < n; i++) {
            int c = read();
            if (c < 0) break;
            b[i] = (jbyte)c;
        }
        return i == 0 ? -1 : i;
    }
    virtual jlong skip(jlong n) {
        jlong k = 0;
        while (k < n && read() >= 0) k++;
        return k;
    }
    void close() {}
};
typedef std::shared_ptr<InputStream> InStream;

class ByteArrayInputStream : public InputStream {
    std::vector<uint8_t> buf;
    int pos = 0;

public:
    explicit ByteArrayInputStream(std::vector<uint8_t> data) : buf(std::move(data)) {}
    explicit ByteArrayInputStream(const Arr<jbyte>& a) : buf((const uint8_t*)a.data(), (const uint8_t*)a.data() + a.length()) {}
    int read() override { return pos < (int)buf.size() ? buf[pos++] : -1; }
    int read(const Arr<jbyte>& b) override {
        int n = b.length();
        if (n == 0) return 0;
        int avail = (int)buf.size() - pos;
        if (avail <= 0) return -1;
        int k = n < avail ? n : avail;
        memcpy(b.data(), buf.data() + pos, k);
        pos += k;
        return k;
    }
    jlong skip(jlong n) override {
        jlong avail = (jlong)buf.size() - pos, k = n < avail ? n : avail;
        if (k < 0) k = 0;
        pos += (int)k;
        return k;
    }
};

class ByteArrayOutputStream {
    std::vector<uint8_t> buf;

public:
    void write(int b) { buf.push_back((uint8_t)b); }
    void close() {}
    Arr<jbyte> toByteArray() const {
        Arr<jbyte> a((int)buf.size());
        if (!buf.empty()) memcpy(a.data(), buf.data(), buf.size());
        return a;
    }
};
typedef ByteArrayOutputStream OutputStream; // the game only writes to byte arrays

/** java.io.DataInputStream.readUTF: big-endian length + modified UTF-8. */
inline String readUTF(InputStream& in) {
    int a = in.read(), b = in.read();
    if ((a | b) < 0) throw JavaException{"EOFException"};
    int len = a << 8 | b;
    String s;
    for (int i = 0; i < len;) {
        int c = in.read();
        if (c < 0) throw JavaException{"EOFException"};
        i++;
        if (c < 0x80) {
            s += (jchar)c;
        } else if ((c & 0xE0) == 0xC0) {
            int c2 = in.read();
            i++;
            s += (jchar)((c & 0x1F) << 6 | (c2 & 0x3F));
        } else {
            int c2 = in.read(), c3 = in.read();
            i += 2;
            s += (jchar)((c & 0x0F) << 12 | (c2 & 0x3F) << 6 | (c3 & 0x3F));
        }
    }
    return s;
}

/** Java's float-to-int cast: truncates, saturates, NaN -> 0 (a plain C++ cast is undefined out of range). */
inline int f2i(double v) {
    if (v != v) return 0;
    if (v >= 2147483647.0) return 2147483647;
    if (v <= -2147483648.0) return (-2147483647 - 1);
    return (int)v;
}
