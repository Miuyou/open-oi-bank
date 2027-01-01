#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][5010], g[2][5010];
void update(int i, int r, int v, int c)
{
    if (v < f[i][r])
    {
        f[i][r] = v;
        g[i][r] = c;
    }
    else if (v == f[i][r])
    {
        g[i][r] += c;
        if (g[i][r] >= mod)
            g[i][r] -= mod;
    }
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    fill(f[0], f[0] + m, n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        x = (x % m + m) % m;
        int u = i & 1, v = u ^ 1;
        copy(f[v], f[v] + m, f[u]);
        copy(g[v], g[v] + m, g[u]);
        update(u, x, 1, 1);
        for (int r = 0; r < m; ++r)
            if (f[v][r] <= n)
                update(u, (r + x) % m, f[v][r] + 1, g[v][r]);
    }
    if (f[n & 1][t] > n)
        cout << "-1 0";
    else
        cout << f[n & 1][t] << ' ' << g[n & 1][t];
}
