using namespace std::chrono;                           // 计时类型和函数在这个命名空间里
unsigned seed; cin >> seed;                            // 记下种子，便于重现输入
mt19937 rng(seed);                                     // 在循环外面初始化一次
vector<int> id(5); iota(all(id), 0);                   // 准备不重复的编号
auto t0 = steady_clock::now();                         // 用单调时钟记录起点
shuffle(all(id), rng);                                 // 打乱后取前几项，就是不放回抽样
int die = uniform_int_distribution<int>(1, 6)(rng);    // 闭区间 1 到 6
double u = uniform_real_distribution<double>(0, 1)(rng);  // 实数区间 [0, 1)
auto t1 = steady_clock::now();                         // 必须与起点用同一种时钟
auto ms = duration_cast<milliseconds>(t1 - t0);        // 不足 1 毫秒的部分舍去
cout << id.front() << ' ' << die;                      // 实际耗时另用 ms.count() 读取
