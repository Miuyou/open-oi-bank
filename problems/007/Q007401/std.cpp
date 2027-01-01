#include <bits/stdc++.h>
using namespace std;
const int N = 200025, mod = 998244353;
long long inv[N], p[N], e[N];
int main()
{
    int n, k, z;
    cin >> n >> k >> z;
    inv[1] = 1;
    for (int i = 2; i <= n + 2 * z; ++i)
        inv[i] = mod - mod / i * inv[mod % i] % mod;
    long long win = 0, steps = 0;
    for (int x = 1; x <= n; ++x)
    {
        int d = min(k, x), l = x - d;
        long long a = (p[x - 1] - (l ? p[l - 1] : 0) + mod) % mod;
        long long b = (e[x - 1] - (l ? e[l - 1] : 0) + mod) % mod;
        win = (d + z - a + mod) % mod * inv[d + 2 * z] % mod;
        steps = (d + z + b) % mod * inv[d] % mod;
        p[x] = (p[x - 1] + win) % mod;
        e[x] = (e[x - 1] + steps) % mod;
    }
    cout << win << ' ' << steps << '\n';
}
