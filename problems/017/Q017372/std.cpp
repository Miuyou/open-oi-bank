#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
int f[4096], g[4096];
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    int lim = 1 << m;
    f[s] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        fill(g, g + lim, 0);
        for (int x = 1; x < lim; ++x)
        {
            g[x ^ a] = (g[x ^ a] + f[x]) % mod;
            g[x ^ b] = (g[x ^ b] + f[x]) % mod;
        }
        copy(g, g + lim, f);
    }
    cout << f[0] * power((mod + 1) / 2, n) % mod;
}
