#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int MOD = 1000000007;
int fact[N], ones[N], pw[N];
int main()
{
    int q, m = 0;
    cin >> q;
    vector<int> a(q);
    for (int &n : a)
    {
        cin >> n;
        m = max(m, n);
    }
    fact[0] = pw[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        fact[i] = 1LL * fact[i - 1] * i % MOD;
        ones[i] = ones[i / 2] + i % 2;
        pw[i] = 1LL * pw[i - 1] * ((MOD + 1) / 2) % MOD;
    }
    for (int n : a)
        printf("%lld\n", 1LL * fact[n] * pw[n - ones[n]] % MOD);
}
