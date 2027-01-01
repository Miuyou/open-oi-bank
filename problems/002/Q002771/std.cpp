#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
struct node
{
    int x, id;
    long long d;
    bool operator<(const node &t) const
    {
        if (d != t.d)
            return d > t.d;
        return id > t.id;
    }
};
vector<edge> v[N];
priority_queue<node> q;
int id[N];
long long d[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    fill(d + 1, d + n + 1, 1LL << 60);
    while (k--)
    {
        int x;
        cin >> x;
        d[x] = 0;
        id[x] = x;
        q.push({x, x, 0});
    }
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (t.d != d[x] || t.id != id[x])
            continue;
        for (auto e : v[x])
        {
            int y = e.y;
            long long w = d[x] + e.w;
            if (w < d[y] || (w == d[y] && id[x] < id[y]))
            {
                d[y] = w;
                id[y] = id[x];
                q.push({y, id[y], w});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", id[i], i == n ? '\n' : ' ');
}
