#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 62;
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
        return d > b.d;
    }
};
int n, m;
vector<long long> b[N];
vector<edge> v[N];
long long d[N];
priority_queue<node> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    for (int i = 1; i <= n; ++i)
    {
        int k;
        cin >> k;
        while (k--)
        {
            long long z;
            cin >> z;
            b[i].push_back(z);
        }
    }
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        if (x == n)
            break;
        for (long long u : b[x])
            if (u == t)
                ++t;
        for (auto e : v[x])
        {
            int y = e.y;
            long long z = t + e.w;
            if (z < d[y])
            {
                d[y] = z;
                q.push({y, z});
            }
        }
    }
    cout << (d[n] == inf ? -1 : d[n]);
}
