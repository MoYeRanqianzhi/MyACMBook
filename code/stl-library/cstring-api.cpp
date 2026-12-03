// 统计以空字符结尾的串里有几个十进制数字；不把负 char 传给 isdigit。
int countDigits(const char* s) {
    int ans = 0;
    for (; *s; ++s) ans += isdigit((unsigned char)*s) != 0;
    return ans;
}
