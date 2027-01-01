#include <bits/stdc++.h>
using namespace std;
const int N = 1610;
int d[N][N], x[N], y[N], n, m;
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
struct node
{
    int l, r, u, v;
} a[N];
long long bfs(int sx, int sy)
{
    queue<pair<int, int>> q;
    q.push({sx, sy});
    d[sx][sy] = -1;
    long long sum = 0;
    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();
        sum += 1LL * (x[i + 1] - x[i]) * (y[j + 1] - y[j]);
        for (int t = 0; t < 4; ++t)
        {
            int u = i + dx[t], v = j + dy[t];
            if (u < 1 || u >= n || v < 1 || v >= m || d[u][v])
                continue;
            d[u][v] = -1;
            q.push({u, v});
        }
    }
    return sum;
}
int main()
{
    int h, w, k;
    cin >> h >> w >> k;
    x[++n] = 1;
    x[++n] = h + 1;
    y[++m] = 1;
    y[++m] = w + 1;
    for (int i = 1; i <= k; ++i)
    {
        int l, r, u, v;
        cin >> l >> r >> u >> v;
        a[i] = {l, r, u + 1, v + 1};
        x[++n] = l;
        x[++n] = u + 1;
        y[++m] = r;
        y[++m] = v + 1;
    }
    sort(x + 1, x + n + 1);
    sort(y + 1, y + m + 1);
    n = unique(x + 1, x + n + 1) - x - 1;
    m = unique(y + 1, y + m + 1) - y - 1;
    for (int i = 1; i <= k; ++i)
    {
        int l = lower_bound(x + 1, x + n + 1, a[i].l) - x;
        int r = lower_bound(y + 1, y + m + 1, a[i].r) - y;
        int u = lower_bound(x + 1, x + n + 1, a[i].u) - x;
        int v = lower_bound(y + 1, y + m + 1, a[i].v) - y;
        d[l][r]++;
        d[l][v]--;
        d[u][r]--;
        d[u][v]++;
    }
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j < m; ++j)
            d[i][j] += d[i - 1][j] + d[i][j - 1] - d[i - 1][j - 1];
    }
    int cnt = 0;
    long long ans = 0;
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j < m; ++j)
        {
            if (d[i][j])
                continue;
            cnt++;
            ans = max(ans, bfs(i, j));
        }
    }
    cout << cnt << " " << ans;
}
