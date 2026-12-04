string word, line;                                    // 第一行是单词，第二行可能有空格
cin >> word;                                          // 遇到空白就停，分隔符还没读掉
cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 丢掉第一行剩余部分
getline(cin, line);                                   // 保留第二行里的空格，行可以为空
array<int, 26> freq{};                                // 输入的单词只含小写字母
for (char c : word) ++freq[c - 'a'];                  // 'a' 对应下标 0
string label = word;                                  // 复制单词，原串不变
label += ':';                                         // 追加一个字符
label += to_string(sz(line));                         // 把整行的字节数转成十进制再追加
auto pos = label.find(':');                           // 刚才加过冒号，一定能找到
int len = stoi(label.substr(pos + 1));                // 从冒号后面取子串并转回整数
cout << label << '\n';                                // 输出拼好的标签
