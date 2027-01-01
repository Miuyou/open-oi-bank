#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int d[N], que[N];
long long f[N][21], g[N][21];
int main()
{
    int n, m, s, t, k, l = 0, r = 0;
    cin >> n >> m >> s >> t >> k;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        fill(f[i], f[i] + k + 1, -inf);
        fill(g[i], g[i] + k + 1, -inf);
        if (!d[i])
            que[r++] = i;
    }
    f[s][0] = 0;
    while (l < r)
    {
        int x = que[l++];
        for (auto e : v[x])
        {
            int y = e.y;
            for (int j = 0; j <= k; ++j)
            {
                long long best = max(f[x][j], g[x][j]);
                if (best != -inf)
                    f[y][j] = max(f[y][j], best + e.w);
                if (j < k && f[x][j] != -inf)
                    g[y][j + 1] = max(g[y][j + 1], f[x][j] + 2LL * e.w);
            }
            if (!--d[y])
                que[r++] = y;
        }
    }
    long long ans = max(f[t][k], g[t][k]);
    if (ans == -inf)
        cout << "Impossible";
    else
        cout << ans;
}
