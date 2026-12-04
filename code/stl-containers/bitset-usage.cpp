bitset<8> seen;                                      // 八位初始都是 0
string bits; cin >> bits;                            // 读八个 0 或 1，最高位在左
bitset<8> mask(bits);                                // 最右字符对应下标 0
seen.set(1);                                         // 记下编号 1
seen[3] = true;                                      // 也可以按下标赋值
seen |= mask;                                        // 合并两组编号
seen.reset(1);                                       // 移除编号 1
bool found = seen.test(3);                           // 读取第 3 位
auto shifted = seen << 1;                            // 每个编号加 1，超出范围的位丢弃
cout << shifted.to_string() << ' ' << seen.count();  // 输出位串和原集合大小
