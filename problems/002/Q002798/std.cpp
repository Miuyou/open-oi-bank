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
const int M = 300000 + 10;
vector<edge> rev[N];
int u[M], y[M], w[M];
long long a[N], b[N];
void dij(int s, int n, vector<edge> g[], long long d[])
{
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != d[x])
            continue;
        for (auto e : g[x])
        {
            if (d[e.y] <= d[x] + e.w)
                continue;
            d[e.y] = d[x] + e.w;
            q.push({e.y, d[e.y]});
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &u[i], &y[i], &w[i]);
        v[u[i]].push_back({y[i], w[i]});
        rev[y[i]].push_back({u[i], w[i]});
    }
    dij(1, n, v, a);
    dij(n, n, rev, b);
    for (int i = 1; i <= m; ++i)
    {
        if (a[u[i]] == inf || b[y[i]] == inf)
        {
            puts("-1");
            continue;
        }
        long long t = a[u[i]] + w[i] + b[y[i]] - a[n];
        printf("%lld\n", t < w[i] ? t : -1);
    }
}
