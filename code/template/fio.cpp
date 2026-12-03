struct FastIn {
    static const int SZ = 1 << 16;
    char buf[SZ];
    int idx = 0, len = 0;
    int gc() {
        if (idx == len) {
            len = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (len <= 0) return -1;
        }
        return buf[idx++];
    }
    int skip() {  // 跳过空白，返回首个非空白字符；输入结束返回 -1
        int c = gc();
        while (c != -1 && isspace(c)) c = gc();
        return c;
    }
    template <class T> FastIn& operator>>(T& x) {  // 整数（含 __int128）
        int c = skip();
        bool neg = c == '-';
        if (neg) c = gc();
        x = 0;
        while (c >= '0' && c <= '9') x = x * 10 + (c - '0'), c = gc();
        if (neg) x = -x;
        return *this;
    }
    FastIn& operator>>(char& ch) {
        ch = (char)skip();
        return *this;
    }
    FastIn& operator>>(string& s) {
        s.clear();
        for (int c = skip(); c != -1 && !isspace(c); c = gc()) s += (char)c;
        return *this;
    }
} fin;
