#include <bits/stdc++.h>
using namespace std;
const int N = 20, mod = 1000000007;
bool a[N][N];
int f[1 << N], g[1 << N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        a[u - 1][v - 1] = 1;
    }
    g[0] = 1;
    int all = (1 << n) - 1;
    for (int s = 1; s <= all; ++s)
    {
        int i = __builtin_ctz(s), t = s ^ (1 << i);
        f[s] = f[t];
        g[s] = g[t];
        for (int j = i + 1; j < n; ++j)
            if ((s >> j & 1) && a[i][j])
            {
                int u = t ^ (1 << j);
                if (f[u] + 1 > f[s])
                {
                    f[s] = f[u] + 1;
                    g[s] = g[u];
                }
                else if (f[u] + 1 == f[s])
                {
                    g[s] = (g[s] + g[u]) % mod;
                }
            }
    }
    cout << f[all] << " " << g[all];
}
