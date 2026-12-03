#include "../prelude.h"
#include "../../code/stl-library/cstring-api.cpp"

int main() {
    mt19937 g(104);
    for (int n = 0; n < 70; ++n) {
        string s; int digits = 0;
        for (int j = 0; j < n; ++j) {
            unsigned char c = 1 + g() % 255; s.push_back(char(c));
            digits += c >= '0' && c <= '9';
        }
        assert(strlen(s.c_str()) == n && countDigits(s.c_str()) == digits);
        for (int k : {0, n / 2, n, n + 1}) {
            vector<char> buf(all(s)); buf.push_back(0);
            dropPrefix(buf.data(), k); assert(buf.data() == s.substr(min(k, n)));
        }
    }
    char buf[12]; memset(buf, 1, sizeof buf);
    for (char c : buf) assert(c == 1);
    memcpy(buf, "abca", 5); memmove(buf+1, buf, 5); assert(strcmp(buf, "aabca") == 0);
    char dst[12]; strcpy(dst, buf); assert(memcmp(dst, buf, 6) == 0);
    assert(memcmp("b", "a", 1) > 0 && strcmp("aa", "b") < 0);
    assert(strchr(dst, 'c') == dst+3 && !strchr(dst, 'x'));
    assert(strstr(dst, "ab") == dst+1 && !strstr(dst, "ac"));
    for (int c = 0; c <= 127; ++c) {
        bool lo = 'a' <= c && c <= 'z', hi = 'A' <= c && c <= 'Z';
        bool num = '0' <= c && c <= '9';
        assert(bool(islower(c)) == lo && bool(isupper(c)) == hi &&
               bool(isalpha(c)) == (lo || hi));
        assert(bool(isdigit(c)) == num && bool(isalnum(c)) == (lo || hi || num));
        assert(bool(isspace(c)) == (c == ' ' || (c >= '\t' && c <= '\r')));
        assert(tolower(c) == (hi ? c+32 : c) && toupper(c) == (lo ? c-32 : c));
    }
}
