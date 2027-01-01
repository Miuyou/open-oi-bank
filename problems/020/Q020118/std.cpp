#include <bits/stdc++.h>
using namespace std;
const int N = 5005, mod = 998244353;
int f[N][32], g[N][32][32];
void add(int &x, int y)
{
    x += y;
    if (x >= mod)
        x -= mod;
}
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
            int h = f[u][x];
            int k = (2 * h + b) % m;
            f[i][p] = (f[v][k] + c) % m;
            add(g[i][p][(f[v][h] + c) % m], 1);
            for (int y = 0; y < m; ++y)
            {
                int z = (2 * y + b) % m;
                add(g[i][p][(f[v][z] + c) % m], g[u][x][y]);
                add(g[i][p][(y + c) % m], g[v][k][y]);
            }
        }
    }
    cout << g[n][s][t] << "\n";
}
