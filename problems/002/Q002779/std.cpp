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
vector<edge> back[N], leftover[N];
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
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        back[y].push_back({x, w});
    }
    dij(1, n, v, a);
    if (a[n] == inf)
    {
        puts("-1");
        return 0;
    }
    dij(n, n, back, b);
    for (int x = 1; x <= n; ++x)
    {
        for (auto e : v[x])
        {
            if (a[x] + e.w + b[e.y] != a[n])
                leftover[x].push_back(e);
        }
    }
    dij(1, n, leftover, a);
    cout << (a[n] == inf ? -1 : a[n]);
}
