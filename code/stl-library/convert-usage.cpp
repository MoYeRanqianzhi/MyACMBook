string line; getline(cin, line);                       // 例如一行逗号分隔的编号
istringstream fields(line);                            // 从这一行逐个切出字段
string field; vector<ll> ids;                          // 各字段都是合法的十进制整数
while (getline(fields, field, ',')) {                  // 分隔符被取走，不在 field 中
    ids.push_back(stoll(field));                       // 字段可能超过 int 范围
}
string token; cin >> token;                            // 例如带单位的 1fkg
size_t pos; int value = stoi(token, &pos, 16);         // 读十六进制，pos 是首个未读下标
string unit = token.substr(pos);                       // 整个串都读完时得到空串
ostringstream label;                                   // 可以像 cout 一样拼接多种类型
label << value << ':' << unit;                         // 把数转回十进制并加上单位
cout << label.str() << ' ' << to_string(ids.front());  // 这里至少有一个编号
