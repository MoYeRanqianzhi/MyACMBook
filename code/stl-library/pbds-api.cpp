#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
using Counts = __gnu_pbds::gp_hash_table<int, int>;
using MeldHeap = __gnu_pbds::priority_queue<
    int, less<int>, __gnu_pbds::pairing_heap_tag>;

// 合并后 b 变空；两个堆都没有元素时，没有最大值。
optional<int> meldMax(MeldHeap& a, MeldHeap& b) {
    a.join(b);
    if (a.empty()) return nullopt;
    return a.top();
}
