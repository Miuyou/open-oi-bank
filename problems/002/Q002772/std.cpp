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
long long b[N], d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &b[i]);
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    fill(d + 1, d + n + 1, inf);
    if (b[1])
    {
        d[1] = 0;
        q.push({1, 0});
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
            int y = e.y;
            long long w = d[x] + e.w;
            if (w < b[y] && w < d[y])
            {
                d[y] = w;
                q.push({y, w});
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", d[i] == inf ? -1 : d[i], i == n ? '\n' : ' ');
}
