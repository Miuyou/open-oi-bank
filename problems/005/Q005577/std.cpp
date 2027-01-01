#include <bits/stdc++.h>
using namespace std;
const int N = 100010;

struct edge
{
    int y, w;
};
struct node
{
    int x;
    long long d;
    bool operator<(const node &b) const
    {
        return d < b.d;
    }
};
int n, m;

long long d[N];
vector<edge> v[N];
priority_queue<node> q;
int main()
{
    int k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    fill(d + 1, d + n + 1, -1);
    while (k--)
    {
        int x;
        long long h;
        cin >> x >> h;
        if (h > d[x])
        {
            d[x] = h;
            q.push({x, h});
        }
    }
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        for (auto [y, w] : v[x])
            if (t - w > d[y])
            {
                d[y] = t - w;
                q.push({y, d[y]});
            }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", d[i]);
}
