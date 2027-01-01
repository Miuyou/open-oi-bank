#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const long long INF = 1LL << 60;
struct Edge
{
    int y;
    long long w;
};
vector<Edge> e;
vector<int> v[N];
int d[N], cur[N];
int add(int x, int y, long long w)
{
    int i = e.size();
    v[x].push_back(i);
    e.push_back({y, w});
    v[y].push_back(i + 1);
    e.push_back({x, 0});
    return i;
}
bool bfs(int n, int s, int t)
{
    fill(d, d + n + 1, -1);
    queue<int> q;
    q.push(s);
    d[s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i : v[x])
        {
            int y = e[i].y;
            if (!e[i].w || d[y] != -1)
                continue;
            d[y] = d[x] + 1;
            q.push(y);
        }
    }
    return d[t] != -1;
}
long long dfs(int x, int t, long long lim)
{
    if (x == t)
        return lim;
    long long ans = 0;
    for (int &j = cur[x]; j < (int)v[x].size(); ++j)
    {
        int i = v[x][j], y = e[i].y;
        if (!e[i].w || d[y] != d[x] + 1)
            continue;
        long long z = dfs(y, t, min(lim - ans, e[i].w));
        e[i].w -= z;
        e[i ^ 1].w += z;
        ans += z;
        if (ans == lim)
            break;
    }
    return ans;
}
long long flow(int n, int s, int t)
{
    long long ans = 0;
    while (bfs(n, s, t))
    {
        fill(cur, cur + n + 1, 0);
        ans += dfs(s, t, INF);
    }
    return ans;
}
int id[N], mask[25];
bool back[N];
void visit(int x)
{
    back[x] = true;
    for (int i : v[x])
    {
        int y = e[i].y;
        if (e[i ^ 1].w && !back[y])
            visit(y);
    }
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        add(x, y, w);
    }
    flow(n, 1, n);
    visit(n);
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] != -1)
            --r;
        else if (!back[i])
            id[i] = ++k;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!id[i])
            continue;
        for (int j : v[i])
        {
            int y = e[j].y;
            if (e[j].w && id[y])
                mask[id[i]] |= 1 << (id[y] - 1);
        }
    }
    int ans = 0;
    for (int p = 0; p < (1 << k); ++p)
    {
        if (__builtin_popcount(p) != r)
            continue;
        bool ok = true;
        for (int i = 1; i <= k; ++i)
        {
            if ((p >> (i - 1) & 1) && (mask[i] & ~p))
                ok = false;
        }
        if (ok)
            ++ans;
    }
    cout << ans;
}
