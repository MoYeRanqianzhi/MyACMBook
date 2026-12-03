ll lo = 0, hi = (ll)1e18;  // 答案在 [lo, hi] 内
while (lo < hi) {
    ll mid = lo + (hi - lo) / 2;
    if (check(mid)) hi = mid;
    else lo = mid + 1;
}
// lo 即为答案
