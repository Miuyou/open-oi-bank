#include <bits/stdc++.h>
using namespace std;
const int N = 510;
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
long long p[N], q[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int s = n + 1, t = n + 2;
    for (int i = 1; i <= n; ++i)
        cin >> p[i] >> q[i];
    long long base = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long a, b, c, w;
        cin >> x >> y >> a >> b >> c >> w;
        base += a;
        q[x] += w - b;
        q[y] += b - a;
        add(x, y, b + c - a - w);
    }
    for (int i = 1; i <= n; ++i)
    {
        long long h = min(p[i], q[i]);
        base += h;
        add(s, i, p[i] - h);
        add(i, t, q[i] - h);
    }
    cout << base + flow(t, s, t);
}
