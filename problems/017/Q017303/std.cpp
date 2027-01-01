#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 10, mod = 1000000007;
int n, a[10], b[10], c[11], f[N][N], g[N][N];
int main()
{
    cin >> n;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    int m = (1 << n) - 1;
    for (int i = 0; i <= m; ++i)
        fill(f[i], f[i] + m + 1, INT_MAX);
    f[0][0] = 0;
    g[0][0] = 1;
    for (int t = 0; t < 2; ++t)
    {
        for (int x = 0; x < m; ++x)
        {
            int i = __builtin_popcount(x) + 1;
            for (int y = 0; y < m; ++y)
                if (__builtin_popcount(y) == i - 1)
                {
                    for (int j = 0; j < n; ++j)
                        if (!(x >> j & 1))
                        {
                            for (int h = 0; h < n; ++h)
                                if (!(y >> h & 1))
                                {
                                    int u = x | (1 << j), v = y | (1 << h);
                                    int e = abs(a[j] + b[h] - c[i]);
                                    if (!t)
                                        f[u][v] = min(f[u][v], max(f[x][y], e));
                                    else if (e <= f[m][m])
                                        g[u][v] = (g[u][v] + g[x][y]) % mod;
                                }
                        }
                }
        }
    }
    cout << f[m][m] << " " << g[m][m];
}
