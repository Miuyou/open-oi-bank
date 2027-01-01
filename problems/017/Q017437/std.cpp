#include <bits/stdc++.h>
using namespace std;
const int N = 360, mod = 998244353;
int c[N][N];
long long f[N], g[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i <= n; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    f[n] = 1;
    for (int j = 1; j <= m; ++j)
    {
        int a;
        cin >> a;
        for (int i = 1; i <= n; ++i)
            g[i] = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (!f[i])
                continue;
            for (int t = max(0, a - n + i); t <= min(a, i); ++t)
            {
                int u = t ? t : i;
                g[u] = (g[u] + f[i] * c[i][t] % mod * c[n - i][a - t]) % mod;
            }
        }
        copy(g + 1, g + n + 1, f + 1);
    }
    cout << f[k];
}
