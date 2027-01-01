#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, sz[N], rt, best;
struct edge
{
    int y, w;
};
vector<edge> v[N];
bool vis[N];
void get(int x, int p, int m)
{
    int mx = 0;
    sz[x] = 1;
    for (auto [y, w] : v[x])
        if (y != p && !vis[y])
        {
            get(y, x, m);
            mx = max(mx, sz[y]);
            sz[x] += sz[y];
        }
    mx = max(mx, m - sz[x]);
    if (mx < best)
    {
        best = mx;
        rt = x;
    }
}
void read()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
}

vector<pair<int, int>> a[N];
int val[N];
long long c[N], s[N], b[N], t[N];
void dfs(int x, int p, int d)
{
    a[x].push_back({rt, d});
    sz[x] = 1;
    for (auto [y, w] : v[x])
        if (!vis[y] && y != p)
        {
            dfs(y, x, d + w);
            sz[x] += sz[y];
        }
}
void work(int u, int m)
{
    best = m + 1;
    get(u, 0, m);
    int x = rt;
    dfs(x, 0, 0);
    vis[x] = 1;
    for (auto [y, w] : v[x])
        if (!vis[y])
            work(y, sz[y]);
}
int main()
{
    read();
    work(1, n);
    while (q--)
    {
        int op, x, w = 0;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            scanf("%d", &w);
            swap(w, val[x]);
            w = val[x] - w;
        }
        int z = 0;
        long long ans = 0;
        for (int i = (int)a[x].size() - 1; i >= 0; --i)
        {
            auto [y, d] = a[x][i];
            if (op == 1)
            {
                c[y] += w;
                s[y] += 1LL * w * d;
                if (z)
                {
                    b[z] += w;
                    t[z] += 1LL * w * d;
                }
            }
            else
                ans += s[y] - t[z] + (c[y] - b[z]) * d;
            z = y;
        }
        if (op == 2)
            printf("%lld\n", ans);
    }
}
