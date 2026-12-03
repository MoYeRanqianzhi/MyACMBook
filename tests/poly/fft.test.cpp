#include "../prelude.h"
#include "../../code/poly/fft.cpp"

int main() {
    mt19937 rng(212);
    for (int t = 0; t < 350; t++) {
        int n = rng() % 65, m = rng() % 65;
        vector<int> a(n), b(m);
        vector<ll> want(n && m ? n + m - 1 : 0);
        for (int& x : a)
            x = (int)(rng() % 20001) - 10000;
        for (int& x : b)
            x = (int)(rng() % 20001) - 10000;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                want[i + j] += (ll)a[i] * b[j];
        assert(fftProduct(a, b) == want);
    }
}
