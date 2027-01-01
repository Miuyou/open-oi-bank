#include <bits/stdc++.h>
using namespace std;
const int N = 420 + 5;
int c[100010];
long long w[N][N], d[N];
bool vis[N], del[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= m; ++i)
    {
        int u, v, a;
        cin >> u >> v >> a;
        int x = c[u], y = c[v];
        if (x == y)
            continue;
        w[x][y] += a;
        w[y][x] += a;
    }
    long long ans = 1LL << 60;
    for (int r = k; r > 1; --r)
    {
        fill(d + 1, d + k + 1, 0);
        fill(vis + 1, vis + k + 1, 0);
        int s = 0;
        for (int i = 1; i <= r; ++i)
        {
            int t = 0;
            for (int j = 1; j <= k; ++j)
            {
                if (!del[j] && !vis[j] && (!t || d[j] > d[t]))
                    t = j;
            }
            if (i == r)
            {
                ans = min(ans, d[t]);
                del[t] = 1;
                for (int j = 1; j <= k; ++j)
                {
                    if (!del[j] && j != s)
                        w[s][j] = w[j][s] = w[s][j] + w[t][j];
                }
                break;
            }
            vis[t] = 1;
            for (int j = 1; j <= k; ++j)
                if (!vis[j] && !del[j])
                    d[j] += w[t][j];
            s = t;
        }
    }
    cout << ans;
}
