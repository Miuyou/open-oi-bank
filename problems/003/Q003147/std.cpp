#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
long long g[N], inv[N];
vector<int> bad;
int main()
{
    int n, t;
    cin >> n >> t;
    g[0] = inv[1] = 1;
    long long s = 1, fac = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (t % i == 0)
            bad.push_back(i);
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
        long long x = s;
        for (int j : bad)
            x -= g[i - j];
        g[i] = (x % mod + mod) * inv[i] % mod;
        s = (s + g[i]) % mod;
        fac = fac * i % mod;
    }
    cout << g[n] * fac % mod << "\n";
}
