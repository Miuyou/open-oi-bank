#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N], st[N], ed[N], tot;
long long a[N];
vector<int> v[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    st[x] = ++tot;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
        {
            dfs(y, x);
            a[x] += a[y];
        }
    ed[x] = tot;
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
}
int jump(int x, int k)
{
    for (int i = 0; i < 18; ++i)
        if (k >> i & 1)
            x = fa[i][x];
    return x;
}
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    x = jump(x, dep[x] - dep[y]);
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[i][x] != fa[i][y])
        {
            x = fa[i][x];
            y = fa[i][y];
        }
    return fa[0][x];
}

int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    read();
    while (q--)
    {
        int r, x, y;
        scanf("%d%d%d", &r, &x, &y);
        int z = lca(x, y);
        for (int u : {lca(r, x), lca(r, y)})
            if (dep[u] > dep[z])
                z = u;
        long long ans = a[z];
        if (z == r)
            ans = a[1];
        else if (st[z] <= st[r] && st[r] <= ed[z])
            ans = a[1] - a[jump(r, dep[r] - dep[z] - 1)];
        printf("%lld\n", ans);
    }
}
