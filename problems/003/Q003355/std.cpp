#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N];
int cnt[N];
void update(int x, long long w, int c)
{
    if (w < d[x])
    {
        d[x] = w;
        cnt[x] = c;
    }
    else if (w == d[x])
        cnt[x] += c;
}
void dfs(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        dfs(e.y, x);
        update(x, d[e.y] + e.w, cnt[e.y]);
    }
}
void solve(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        update(e.y, d[x] + e.w, cnt[x]);
        solve(e.y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &cnt[i]);
        if (!cnt[i])
            d[i] = inf;
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    solve(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", d[i], i < n ? ' ' : '\n');
    for (int i = 1; i <= n; ++i)
        printf("%d%c", cnt[i], i < n ? ' ' : '\n');
}
