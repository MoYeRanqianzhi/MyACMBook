vector<int> minp, primes, phi;
void sieve(int n) {
    minp.assign(n + 1, 0), phi.assign(n + 1, 0), primes.clear();
    if (n >= 1) phi[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!minp[i]) minp[i] = i, phi[i] = i - 1, primes.push_back(i);
        for (int p : primes) {
            if (p > minp[i] || (ll)i * p > n) break;
            minp[i * p] = p;
            phi[i * p] = phi[i] * (p == minp[i] ? p : p - 1);
        }
    }
}
