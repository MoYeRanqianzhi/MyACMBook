char s[32]{}; cin >> s;                             // C++20 按容量读一个单词，末尾补零
size_t n = strlen(s);                               // 不含终止符的字节数
char copy[32]; strcpy(copy, s);                     // 目标空间够大，两段不重叠
int digits = 0;                                     // 数一数单词里有几个数字
for (size_t i = 0; i < n; ++i) {                    // 按字节访问
    auto c = (unsigned char)s[i];                   // 避免把负 char 传给分类函数
    digits += isdigit(c) != 0;                      // 真值未必等于 1
    s[i] = char(tolower(c));                        // 只改大写字母
}
char* sep = strchr(s, ':');                         // 查找分隔符，找不到返回 nullptr
if (sep) memmove(s, sep + 1, strlen(sep + 1) + 1);  // 连同终止符一起搬
char backup[32];                              // 给原单词留一个可修改的备份
memset(backup, 0, sizeof backup);             // 按字节清零，不是逐个整数赋值
memcpy(backup, copy, n + 1);                  // 不重叠，长度要算上终止符
bool identical = memcmp(backup, copy, n) == 0;  // 比较前 n 个字节，不读取其后内容
const char* part = strstr(backup, ":");       // 找不到子串时得到空指针
cout << copy << ' ' << s << ' ' << digits;          // 输出原串、处理后的串和计数
