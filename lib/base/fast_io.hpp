#pragma once
#include <bits/stdc++.h>

namespace vc {

// 快速整数读写（fread/fwrite 缓冲）；不要和 cin/cout 混用。
struct fast_io {
    static constexpr int BUF = 1 << 16;

    FILE* in;
    FILE* out;
    std::array<char, BUF> ibuf{}, obuf{};
    int ipos = 0, ilen = 0, olen = 0;

    explicit fast_io(FILE* in_ = stdin, FILE* out_ = stdout)
        : in(in_), out(out_) {}

    ~fast_io() { flush(); }

    int get_char() {
        if (ipos == ilen) {
            ilen = (int)fread(ibuf.data(), 1, BUF, in);
            ipos = 0;
            if (ilen == 0) return -1;
        }
        return (unsigned char)ibuf[ipos++];
    }

    template <class T>
    bool read(T& x) {
        static_assert(std::is_integral<T>::value, "integer only");
        int c = get_char();
        while (c != -1 && c <= ' ') c = get_char();
        if (c == -1) return false;

        bool neg = false;
        if (c == '-') {
            neg = true;
            c = get_char();
        }
        using U = typename std::make_unsigned<T>::type;
        U v = 0;
        while (c >= '0' && c <= '9') {
            v = v * 10 + (c - '0');
            c = get_char();
        }
        x = neg ? (T)(U(0) - v) : (T)v;
        return true;
    }

    template <class T>
    void write(T x) {
        static_assert(std::is_integral<T>::value, "integer only");
        using U = typename std::make_unsigned<T>::type;
        U v;
        if constexpr (std::is_signed<T>::value) {
            if (x < 0) {
                put_char('-');
                v = (U)(-(x + 1)) + 1;
            } else {
                v = (U)x;
            }
        } else {
            v = (U)x;
        }

        char s[32];
        int len = 0;
        do {
            s[len++] = char('0' + v % 10);
            v /= 10;
        } while (v);
        while (len) put_char(s[--len]);
    }

    void writeln() { put_char('\n'); }

    template <class T>
    void writeln(T x) {
        write(x);
        put_char('\n');
    }

    void put_char(char c) {
        if (olen == BUF) flush();
        obuf[olen++] = c;
    }

    void write_string(const std::string& s) {
        for (char c : s) put_char(c);
    }

    void read_string(std::string& s) {
        s.clear();
        int c = get_char();
        while (c != -1 && c <= ' ') c = get_char();
        while (c != -1 && c > ' ') {
            s.push_back((char)c);
            c = get_char();
        }
    }

    void flush() {
        if (olen) {
            fwrite(obuf.data(), 1, olen, out);
            olen = 0;
        }
    }
};

} // namespace vc
