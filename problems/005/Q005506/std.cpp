#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N], st[N], ed[N], tot;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int a[N], b[N], c[N];
long long d[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    st[x] = ++tot;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (auto [y, w] : v[x])
        if (y != f)
        {
            d[y] = d[x] + w;
            dfs(y, x);
        }
    ed[x] = tot;
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        a[i] = x;
        b[i] = y;
        c[i] = w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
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

long long f[N];
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        f[x] += w;
}
long long get(int x)
{
    long long sum = d[x];
    for (int i = st[x]; i; i -= i & -i)
        sum += f[i];
    return sum;
}
int main()
{
    scanf("%d%d", &n, &q);
    read();
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            int u = dep[a[x]] > dep[b[x]] ? a[x] : b[x];
            add(st[u], y - c[x]);
            add(ed[u] + 1, c[x] - y);
            c[x] = y;
        }
        else
            printf("%lld\n", get(x) + get(y) - 2 * get(lca(x, y)));
    }
}
