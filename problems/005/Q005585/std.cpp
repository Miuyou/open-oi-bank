#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = -1;
struct edge
{
    int y, a, b, k, w;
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

vector<edge> v[N];
long long d[N];
priority_queue<node> q;
int main()
{
    long long D;
    cin >> n >> m >> D;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, a, b, k, w;
        cin >> x >> y >> a >> b >> k >> w;
        v[y].push_back({x, a, b, k, w});
    }
    fill(d + 1, d + n + 1, inf);
    d[n] = D;
    q.push({n, D});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;

        for (auto e : v[x])
        {
            int y = e.y;
            if (t < 1LL * e.a + e.w)
                continue;
            long long j = min(e.k - 1LL, (t - e.a - e.w) / e.b);
            long long z = e.a + j * e.b;
            if (z > d[y])
            {
                d[y] = z;
                q.push({y, z});
            }
        }
    }
    for (int i = 1; i < n; ++i)
        printf("%lld ", d[i]);
}
