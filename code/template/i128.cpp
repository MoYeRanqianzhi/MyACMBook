__int128 read128() {
    string s;
    cin >> s;
    __int128 x = 0;
    for (size_t i = (s[0] == '-'); i < s.size(); i++) x = x * 10 + (s[i] - '0');
    return s[0] == '-' ? -x : x;
}
void print128(__int128 x) {
    if (x < 0) cout << '-', x = -x;
    string s;
    do s += char('0' + x % 10), x /= 10;
    while (x);
    cout << string(s.rbegin(), s.rend());
}
