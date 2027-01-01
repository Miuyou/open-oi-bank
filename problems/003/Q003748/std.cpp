#include <bits/stdc++.h>
using namespace std;
const int N = 310;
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
bool vis[N];
int pre[N];
bool path(int x, int t)
{
    if (x == t)
        return true;
    vis[x] = true;
    for (int i : v[x])
    {
        if ((i & 1) || !e[i ^ 1].w)
            continue;
        int y = e[i].y;
        if (vis[y])
            continue;
        pre[y] = i;
        if (path(y, t))
            return true;
    }
    return false;
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        add(x, y, 1);
    }
    int k = flow(n, s, t);
    cout << k << "\n";
    while (k--)
    {
        memset(vis, 0, sizeof vis);
        path(s, t);
        vector<int> p;
        for (int x = t; x != s;)
        {
            int i = pre[x];
            p.push_back(i / 2 + 1);
            e[i ^ 1].w = 0;
            x = e[i ^ 1].y;
        }
        reverse(p.begin(), p.end());
        cout << p.size();
        for (int i : p)
            cout << " " << i;
        cout << "\n";
    }
}
