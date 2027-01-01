#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 998244353;
int f[N][N], g[N][N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    g[n][m] = 1;
    for (int i = n; i >= 0; --i)
        for (int j = m; j >= 0; --j)
            if (i < n || j < m)
                g[i][j] = (g[i + 1][j] + g[i][j + 1]) % mod;
    long long s1 = 0, s2 = 0;
    f[0][0] = 1;
    for (int i = 0; i <= n; ++i)
    {
        for (int j = 0; j <= m; ++j)
        {
            if (abs(i - j) >= k || i + j == n + m)
                continue;
            long long z = 1LL * f[i][j] * g[i][j] % mod;
            s1 = (s1 + z) % mod;
            s2 = (s2 + (2 * i + 2 * j + 1) * z) % mod;
            if (i < n)
                f[i + 1][j] = (f[i + 1][j] + f[i][j]) % mod;
            if (j < m)
                f[i][j + 1] = (f[i][j + 1] + f[i][j]) % mod;
        }
    }
    cout << ((g[0][0] * s2 - s1 * s1) % mod + mod) % mod;
}
