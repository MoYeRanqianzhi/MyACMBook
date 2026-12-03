// 统计以空字符结尾的串里有几个十进制数字；不把负 char 传给 isdigit。
int countDigits(const char* s) {
    int ans = 0;
    for (; *s; ++s) ans += isdigit((unsigned char)*s) != 0;
    return ans;
}

// s 是可写的 C 字符串；跳过至多 k 个字节，把剩余部分移回开头。
void dropPrefix(char* s, size_t k) {
    size_t n = strlen(s), skip = min(n, k);
    memmove(s, s + skip, n - skip + 1);  // 多搬一个字节，保留终止符。
}
