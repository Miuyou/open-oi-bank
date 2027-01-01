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
int a[M], b[M], w[M], cnt[N];
long long dis[N];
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
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
        v[b[i]].push_back({a[i], w[i]});
    }
    dij(n, n, v, dis);
    for (int i = 1; i <= m; ++i)
    {
        if (dis[a[i]] == w[i] + dis[b[i]])
            cnt[a[i]]++;
    }
    int l = 0, r = 0;
    while (k--)
    {
        int p;
        scanf("%d", &p);
        if (dis[a[p]] != w[p] + dis[b[p]])
        {
            l++;
            r++;
        }
        else if (cnt[a[p]] > 1)
            r++;
    }
    cout << l << " " << r;
}
