#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], id[N];
long long f[N], g[N], ans[N];
struct edge
{
    int y, w;
};
vector<edge> v[N];
void dfs(int x, int p)
{
    for (auto [y, w] : v[x])
        if (y != p)
        {
            dfs(y, x);
            long long t = max(f[y], 1LL * a[y]) + w;
            if (t > f[x])
            {
                g[x] = f[x];
                f[x] = t;
                id[x] = y;
            }
            else
                g[x] = max(g[x], t);
        }
}
void work(int x, int p, long long up)
{
    ans[x] = max(up, f[x]);
    up = max(up, 1LL * a[x]);
    for (auto [y, w] : v[x])
        if (y != p)
            work(y, x, max(up, id[x] == y ? g[x] : f[x]) + w);
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    work(1, 0, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
