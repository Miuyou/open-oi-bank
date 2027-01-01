#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 13, K = 16, mod = 1000000007;
int f[M][K], g[K];
int main()
{
    int n, m, k, q;
    cin >> n >> m >> k >> q;
    int lim = 1 << m;
    for (int s = 0; s < lim; ++s)
        f[s][0] = 1;
    while (n--)
    {
        int a, w;
        cin >> a >> w;
        copy(f[a], f[a] + k, g);
        for (int r = 0; r < k; ++r)
        {
            int t = (r + w) % k;
            g[t] = (g[t] + f[a][r]) % mod;
        }
        copy(g, g + k, f[a]);
    }
    for (int j = 0; j < m; ++j)
    {
        for (int s = 0; s < lim; ++s)
            if (s >> j & 1)
            {
                int t = s ^ (1 << j);
                fill(g, g + k, 0);
                for (int u = 0; u < k; ++u)
                {
                    for (int v = 0; v < k; ++v)
                    {
                        int r = (u + v) % k;
                        g[r] = (g[r] + 1LL * f[s][u] * f[t][v]) % mod;
                    }
                }
                copy(g, g + k, f[s]);
            }
    }
    while (q--)
    {
        int s, r;
        cin >> s >> r;
        cout << f[s][r] << "\n";
    }
}
