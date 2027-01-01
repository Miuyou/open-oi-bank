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
struct item
{
    int x;
    long long w;
    bool operator<(const item &t) const
    {
        if (w != t.w)
            return w < t.w;
        return x < t.x;
    }
};
long long dist[N], last[N];
vector<item> a;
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
    fill(last + 1, last + n + 1, inf);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        if (x == n)
            continue;
        if (y == n)
            last[x] = min(last[x], (long long)w);
        else
            v[x].push_back({y, w});
    }
    dij(1, n, v, dist);
    for (int i = 1; i < n; ++i)
    {
        if (dist[i] != inf && last[i] != inf)
            a.push_back({i, dist[i] + last[i]});
    }
    if (a.size() < 2)
    {
        cout << -1;
        return 0;
    }
    sort(a.begin(), a.end());
    int x = a[0].x, y = a[1].x;
    if (x > y)
        swap(x, y);
    cout << a[0].w + a[1].w << " " << x << " " << y;
}
