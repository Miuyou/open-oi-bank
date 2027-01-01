#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const long long inf = 1LL << 62;
struct edge
{
    int u, v;
    long long w;
};
int pre[N], id[N], vis[N];
long long d[N];
long long solve(int n, int rt, vector<edge> a)
{
    long long ans = 0;
    while (1)
    {
        for (int i = 1; i <= n; ++i)
        {
            d[i] = inf;
            id[i] = vis[i] = 0;
        }
        for (auto e : a)
            if (e.u != e.v && e.w < d[e.v])
            {
                d[e.v] = e.w;
                pre[e.v] = e.u;
            }
        d[rt] = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (d[i] == inf)
                return -1;
            ans += d[i];
        }
        int k = 0;
        for (int i = 1; i <= n; ++i)
        {
            int x = i;
            while (x != rt && !id[x] && !vis[x])
            {
                vis[x] = i;
                x = pre[x];
            }
            if (x != rt && !id[x] && vis[x] == i)
            {
                ++k;
                int y = x;
                do
                {
                    id[y] = k;
                    y = pre[y];
                } while (y != x);
            }
        }
        if (!k)
            return ans;
        for (int i = 1; i <= n; ++i)
            if (!id[i])
                id[i] = ++k;
        int t = 0;
        for (auto e : a)
            if (id[e.u] != id[e.v])
                a[t++] = {id[e.u], id[e.v], e.w - d[e.v]};
        a.resize(t);
        rt = id[rt];
        n = k;
    }
}

int main()
{
    int n, m;
    cin >> n >> m;
    const long long k = 10000000000000LL;
    vector<edge> a(m);
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        a.push_back({n + 1, i, k + x});
    }
    for (int i = 0; i < m; ++i)
        cin >> a[i].u >> a[i].v >> a[i].w;
    long long ans = solve(n + 1, n + 1, a);
    cout << (ans >= 2 * k ? -1 : ans - k);
}
