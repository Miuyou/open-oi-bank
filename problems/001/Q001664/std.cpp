#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
struct edge
{
    int v, id;
};
vector<edge> e[N];
int p[N], sz[N], x[N], y[N], need[N];
char ans[N];
int findroot(int u)
{
    if (p[u] == u)
        return u;
    return p[u] = findroot(p[u]);
}
void dfs(int u, int fa)
{
    for (auto [v, id] : e[u])
    {
        if (v == fa)
            continue;
        dfs(v, u);
        if (need[v])
            ans[id] = '1', need[u] ^= 1;
    }
}
int main()
{
    int n, m, q;
    string a, b;
    cin >> n >> m >> q >> a >> b;
    a += b;
    for (int i = 1; i <= n + m; ++i)
    {
        need[i] = a[i - 1] - '0';
        p[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d", &x[i], &y[i]);
        y[i] += n;
    }
    for (int i = q; i >= 1; --i)
    {
        ans[i] = '0';
        int u = findroot(x[i]), v = findroot(y[i]);
        if (u == v)
            continue;
        if (sz[u] < sz[v])
            swap(u, v);
        p[v] = u;
        sz[u] += sz[v];
        e[x[i]].push_back({y[i], i});
        e[y[i]].push_back({x[i], i});
    }
    for (int i = 1; i <= n + m; ++i)
        if (p[i] == i)
        {
            dfs(i, 0);
            if (need[i])
            {
                cout << -1;
                return 0;
            }
        }
    cout << ans + 1;
}
