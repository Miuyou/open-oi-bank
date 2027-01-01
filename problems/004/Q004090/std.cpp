#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const long long INF = 1LL << 60;
struct Edge
{
    int y, w;
};
struct Node
{
    int x;
    long long d;
    bool operator<(const Node &b) const
    {
        return d > b.d;
    }
};
vector<Edge> v[N];
int low[N], p[N], deg[N];
long long d[N];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    fill(low + 1, low + n + 1, INT_MAX);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        if (y == r)
            continue;
        v[x].push_back({y, w});
        if (w < low[y])
        {
            low[y] = w;
            p[y] = x;
        }
    }
    long long base = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i == r)
            continue;
        ++deg[p[i]];
        base += low[i];
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i])
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        if (x != r && !--deg[p[x]])
            q.push(p[x]);
    }
    if (!*max_element(deg + 1, deg + n + 1))
    {
        cout << base;
        return 0;
    }
    fill(d + 1, d + n + 1, INF);
    priority_queue<Node> h;
    d[r] = 0;
    h.push({r, 0});
    while (!h.empty())
    {
        auto [x, z] = h.top();
        h.pop();
        if (d[x] != z)
            continue;
        if (deg[x])
        {
            cout << base + z;
            return 0;
        }
        for (auto [y, w] : v[x])
        {
            if (z + w - low[y] < d[y])
            {
                d[y] = z + w - low[y];
                h.push({y, d[y]});
            }
        }
    }
    cout << -1;
}
