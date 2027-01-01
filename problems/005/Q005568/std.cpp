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

const int mod = 998244353;
long long a[N], b[N], f[N], h[N];
vector<edge> v[N], u[N];
void work(vector<edge> g[], int s, long long d[], long long cnt[])
{
    priority_queue<node> q;
    fill(d + 1, d + n + 1, inf);
    cnt[s] = 1;
    d[s] = 0;
    q.push({s, 0});
    while (!q.empty())
    {
        auto [x, t] = q.top();
        q.pop();
        if (d[x] != t)
            continue;
        for (auto [y, w] : g[x])
        {
            if (t + w < d[y])
            {
                cnt[y] = cnt[x];
                d[y] = t + w;
                q.push({y, d[y]});
            }
            else if (t + w == d[y])
                cnt[y] = (cnt[y] + cnt[x]) % mod;
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        u[y].push_back({x, w});
    }
    work(v, 1, a, f);
    work(u, n, b, h);
    for (int i = 1; i <= n; ++i)
    {
        long long t = 0;
        if (a[i] != inf && b[i] != inf && a[i] + b[i] == a[n])
            t = f[i] * h[i] % mod;
        printf("%lld ", t);
    }
}
