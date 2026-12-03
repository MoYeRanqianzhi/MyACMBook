// 拿走不超过预算的最高报价，没有这样的报价就返回空。
optional<int> buy(multiset<int>& prices, int budget) {
    auto it = prices.upper_bound(budget);
    if (it == prices.begin()) return nullopt;
    int price = *--it;
    prices.erase(it);  // 只拿走这一份，相同报价可以留到下一次。
    return price;
}
