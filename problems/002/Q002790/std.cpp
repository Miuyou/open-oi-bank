#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long inf = 1LL << 60;
struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
vector<edge> v[N];
priority_queue<node> q;
vector<edge> rev[N];
long long d[N], e[N], f[N];
void dij(int s, int n, vector<edge> g[], long long dis[])
{
    fill(dis + 1, dis + n + 1, inf);
    dis[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != dis[x])
            continue;
        for (auto t2 : g[x])
        {
            if (dis[t2.y] <= dis[x] + t2.w)
                continue;
            dis[t2.y] = dis[x] + t2.w;
            q.push({t2.y, dis[t2.y]});
        }
    }
}
int main()
{
    int n, m, a, b, t;
    cin >> n >> m >> a >> b >> t;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        rev[y].push_back({x, w});
    }
    dij(a, n, v, d);
    dij(b, n, v, e);
    dij(t, n, rev, f);
    long long ans = inf;
    int pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] + e[i] + f[i] < ans)
        {
            ans = d[i] + e[i] + f[i];
            pos = i;
        }
    }
    if (!pos)
        cout << -1;
    else
        cout << ans << " " << pos;
}
