#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1LL << 60;
int a[N][N], id[N * 2][3];
long long f[N][N], g[N][N], v[N * 2][3];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            if (i == 1 && j == 1)
                f[i][j] = a[i][j];
            else
                f[i][j] = a[i][j] + max(i > 1 ? f[i - 1][j] : -inf, j > 1 ? f[i][j - 1] : -inf);
        }
    }
    for (int i = 2; i <= n + m; ++i)
        fill(v[i], v[i] + 3, -inf);
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            if (i == n && j == m)
                g[i][j] = a[i][j];
            else
                g[i][j] = a[i][j] + max(i < n ? g[i + 1][j] : -inf, j < m ? g[i][j + 1] : -inf);
            int d = i + j, u = i;
            long long t = f[i][j] + g[i][j] - a[i][j];
            for (int k = 0; k < 3; ++k)
                if (t > v[d][k])
                {
                    swap(t, v[d][k]);
                    swap(u, id[d][k]);
                }
        }
    }
    while (q--)
    {
        int x, y, u, w;
        cin >> x >> y >> u >> w;
        long long d = 1LL * a[u][w] - a[x][y];
        long long ans = max(f[x][y] + g[x][y] - a[x][y] + d, f[u][w] + g[u][w] - a[u][w] - d);
        int t = x + y;
        for (int i = 0; i < 3; ++i)
            if (id[t][i] != x && id[t][i] != u)
                ans = max(ans, v[t][i]);
        cout << ans << "\n";
    }
}
