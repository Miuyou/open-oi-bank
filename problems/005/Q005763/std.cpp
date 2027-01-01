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

int lockid[N];
int main()
{
    int n, m;
    cin >> n >> m;
    vector<edge> e(m + 1), a;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        long long w;
        cin >> x >> y >> w >> c;
        e[i] = {x, y, w};
        if (c)
        {
            if (y == 1 || lockid[y])
            {
                cout << -1;
                return 0;
            }
            lockid[y] = i;
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        int x = lockid[e[i].v];
        if (!x || x == i)
            a.push_back(e[i]);
    }
    cout << solve(n, 1, a);
}
