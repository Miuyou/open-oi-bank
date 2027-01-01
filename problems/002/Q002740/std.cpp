#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int y, w;
};
vector<Edge> v[N];
bool vis[N];
int from[N];
long long a[N], b[N], best[4], ans, radius;
void dfs(int x, int p)
{
    vis[x] = true;
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == p)
            continue;
        dfs(y, x);
        long long w = a[y] + e.w;
        if (w > a[x])
        {
            b[x] = a[x];
            a[x] = w;
            from[x] = y;
        }
        else
            b[x] = max(b[x], w);
    }
}
void work(int x, int p, long long up)
{
    long long far = max(up, a[x]);
    radius = min(radius, far);
    ans = max(ans, far);
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == p)
            continue;
        long long d = from[x] == y ? b[x] : a[x];
        work(y, x, max(up, d) + e.w);
    }
}
int main()
{
    int n, m, c = 0;
    long long L;
    cin >> n >> m >> L;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        dfs(i, 0);
        radius = LLONG_MAX;
        work(i, 0, 0);
        for (int j = 1; j <= 3; ++j)
            if (radius > best[j])
                swap(radius, best[j]);
        c++;
    }
    if (c >= 2)
        ans = max(ans, best[1] + best[2] + L);
    if (c >= 3)
        ans = max(ans, best[2] + best[3] + 2 * L);
    cout << ans;
}
