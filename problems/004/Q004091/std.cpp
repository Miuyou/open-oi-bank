#include <bits/stdc++.h>
using namespace std;
const long long INF = 1LL << 60;
struct Edge
{
    int x, y;
    long long w;
};
long long solve(int n, int r, vector<Edge> &e)
{
    vector<int> pre(n + 1, -1);
    for (int i = 0; i < (int)e.size(); ++i)
    {
        auto [x, y, w] = e[i];
        if (y == r || x == y)
            continue;
        if (pre[y] == -1 || w < e[pre[y]].w)
            pre[y] = i;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i == r)
            continue;
        if (pre[i] == -1)
            return INF;
        ans += e[pre[i]].w;
    }
    vector<int> vis(n + 1), id(n + 1);
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = i;
        while (x != r && !vis[x])
        {
            vis[x] = i;
            x = e[pre[x]].x;
        }
        if (x == r || vis[x] != i)
            continue;
        ++k;
        int y = x;
        do
        {
            id[y] = k;
            y = e[pre[y]].x;
        } while (y != x);
    }
    if (!k)
        return ans;
    for (int i = 1; i <= n; ++i)
    {
        if (!id[i])
            id[i] = ++k;
    }
    vector<Edge> a;
    for (auto [x, y, w] : e)
    {
        if (y == r || id[x] == id[y])
            continue;
        a.push_back({id[x], id[y], w - e[pre[y]].w});
    }
    long long res = solve(k, id[r], a);
    if (res == INF)
        return INF;
    return ans + res;
}
const int N = 260;
struct Line
{
    int y, t, c;
};
vector<Line> v[N];
long long d[N];
bool vis[N];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, t, c;
        cin >> x >> y >> t >> c;
        v[x].push_back({y, t, c});
    }
    fill(d + 1, d + n + 1, INF);
    d[r] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!x || d[j] < d[x]))
                x = j;
        }
        if (d[x] == INF)
        {
            cout << -1;
            return 0;
        }
        vis[x] = true;
        for (auto [y, t, c] : v[x])
            d[y] = min(d[y], d[x] + t);
    }
    vector<Edge> e;
    for (int x = 1; x <= n; ++x)
    {
        for (auto [y, t, c] : v[x])
        {
            if (d[x] + t == d[y])
                e.push_back({x, y, c});
        }
    }
    long long ans = solve(n, r, e);
    cout << (ans == INF ? -1 : ans);
}
