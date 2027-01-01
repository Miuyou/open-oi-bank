#include <bits/stdc++.h>
using namespace std;
const int N = 20000 + 5, K = 500 + 5, mod = 1000000007;
int p[N], b[N], sz[N], f[N][K], g[K];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        sz[i] = 1;
        f[i][0] = f[i][1] = 1;
    }
    for (int v = n; v >= 1; --v)
    {
        if (b[v] != -1)
            f[v][b[v]] = 0;
        if (v == 1)
            break;
        int u = p[v], m = min(k, sz[u] + sz[v]);
        fill(g, g + m + 1, 0);
        for (int i = 0; i <= min(sz[u], k); ++i)
        {
            for (int j = 0; j <= min(sz[v], k - i); ++j)
            {
                long long add = 1LL * f[u][i] * f[v][j];
                g[i + j] = int((g[i + j] + add) % mod);
            }
        }
        copy(g, g + m + 1, f[u]);
        sz[u] += sz[v];
    }
    for (int i = 0; i <= k; ++i)
    {
        if (i > 0)
            cout << " ";
        cout << f[1][i];
    }
    cout << "\n";
}
