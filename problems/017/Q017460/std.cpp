#include <bits/stdc++.h>
using namespace std;
const int N = 40010, M = 31, mod = 998244353;
int p[N], k[N], h[N], c[M][M], f[N][M];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> p[i] >> w >> k[i];
        h[i] = max(k[i], h[p[i]]);
        m = max(m, h[i]);
        f[i][0] = w % mod;
    }
    for (int i = 0; i <= m; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int i = n; i > 1; --i)
    {
        int u = p[i];
        for (int j = 0; j <= h[u]; ++j)
        {
            for (int t = 0; t <= j; ++t)
                f[u][j] = (f[u][j] + 1LL * c[j][t] * f[i][t]) % mod;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i][k[i]] << " ";
}
