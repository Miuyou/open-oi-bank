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
const int mod = 1000000007;
long long a[N], b[N], f[N], g[N];
void dij(int s, int n, long long d[], long long cnt[])
{
    fill(d + 1, d + n + 1, inf);
    d[s] = 0;
    cnt[s] = 1;
    q.push({s, 0});
    while (!q.empty())
    {
        node t = q.top();
        q.pop();
        int x = t.x;
        if (d[x] != t.d)
            continue;
        for (auto e : v[x])
        {
            int y = e.y;
            long long z = d[x] + e.w;
            if (z < d[y])
            {
                d[y] = z;
                cnt[y] = cnt[x];
                q.push({y, z});
            }
            else if (z == d[y])
                cnt[y] = (cnt[y] + cnt[x]) % mod;
        }
    }
}
long long square(long long x)
{
    x %= mod;
    return x * x % mod;
}
int main()
{
    int n, m, p, r;
    cin >> n >> m >> p >> r;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dij(1, n, a, f);
    if (a[n] == inf)
    {
        puts("0");
        return 0;
    }
    dij(n, n, b, g);
    long long ans = square(f[n]), pos = a[n] * p;
    for (int x = 1; x <= n; ++x)
    {
        if (a[x] + b[x] != a[n])
            continue;
        if (a[x] * (p + r) == pos)
            ans -= square(f[x] * g[x]);
        if (a[x] * (p + r) >= pos)
            continue;
        for (auto e : v[x])
        {
            if (a[x] + e.w + b[e.y] != a[n])
                continue;
            if ((a[x] + e.w) * (p + r) > pos)
                ans -= square(f[x] * g[e.y]);
        }
    }
    cout << (ans % mod + mod) % mod;
}
