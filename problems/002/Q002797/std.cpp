#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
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
struct stop
{
    int c, id;
    bool operator<(const stop &b) const
    {
        return c < b.c;
    }
};
vector<stop> a[100010];
long long d[N];
void add(int x, int y, int w)
{
    v[x].push_back({y, w});
    v[y].push_back({x, w});
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, w;
        scanf("%d%d%d%d", &x, &y, &c, &w);
        a[x].push_back({c, 2 * i - 1});
        a[y].push_back({c, 2 * i});
        add(2 * i - 1, 2 * i, w);
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(a[i].begin(), a[i].end());
        for (int j = 1; j < (int)a[i].size(); ++j)
        {
            stop x = a[i][j - 1], y = a[i][j];
            add(x.id, y.id, y.c - x.c);
        }
    }
    fill(d + 1, d + 2 * m + 1, inf);
    for (auto x : a[1])
    {
        d[x.id] = 0;
        q.push({x.id, 0});
    }
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != d[x])
            continue;
        for (auto e : v[x])
        {
            if (d[e.y] <= d[x] + e.w)
                continue;
            d[e.y] = d[x] + e.w;
            q.push({e.y, d[e.y]});
        }
    }
    long long ans = inf;
    for (auto x : a[n])
        ans = min(ans, d[x.id]);
    cout << (ans == inf ? -1 : ans);
}
