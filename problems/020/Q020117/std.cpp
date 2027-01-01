#include <bits/stdc++.h>
using namespace std;
const int N = 100005, mod = 998244353;
int f[N][32], g[N][32];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 0; i < m; ++i)
        f[0][i] = i;
    for (int i = 1; i <= n; ++i)
    {
        int u, v, a, b, c;
        cin >> u >> v >> a >> b >> c;
        for (int p = 0; p < m; ++p)
        {
            int x = (p + a) % m;
            int y = (2 * f[u][x] + b) % m;
            f[i][p] = (f[v][y] + c) % m;
            g[i][p] = (g[u][x] + (y == t) + g[v][y]) % mod;
        }
    }
    cout << f[n][s] << " " << g[n][s] << "\n";
}
