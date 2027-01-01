#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, tot, fa[N], dep[N], son[N], sz[N], top[N], dfn[N];
vector<int> v[N];
void dfs(int x, int f)
{
    fa[x] = f;
    dep[x] = dep[f] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        if (y == f)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void dfs2(int x, int t)
{
    top[x] = t;
    dfn[x] = ++tot;
    if (son[x])
        dfs2(son[x], t);
    for (int y : v[x])
        if (y != fa[x] && y != son[x])
            dfs2(y, y);
}
void init()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    dfs2(1, 1);
}

const int mod = 998244353;
int p[N];
struct node
{
    int len, x, y;
} tr[N * 4];
node join(node a, node b)
{
    return {a.len + b.len, int((1LL * a.x * p[b.len] + b.x) % mod),
            int((1LL * b.y * p[a.len] + a.y) % mod)};
}
void change(int u, int l, int r, int x, int d)
{
    if (l == r)
    {
        tr[u] = {1, d, d};
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(u * 2, l, mid, x, d);
    else
        change(u * 2 + 1, mid + 1, r, x, d);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
node get(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[u];
    int mid = (l + r) / 2;
    if (y <= mid)
        return get(u * 2, l, mid, x, y);
    if (x > mid)
        return get(u * 2 + 1, mid + 1, r, x, y);
    return join(get(u * 2, l, mid, x, y), get(u * 2 + 1, mid + 1, r, x, y));
}
node readpath(int x, int y)
{
    node a = get(1, 1, n, min(dfn[x], dfn[y]), max(dfn[x], dfn[y]));
    if (dep[x] > dep[y])
        swap(a.x, a.y);
    return a;
}
int main()
{
    init();
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = 10LL * p[i - 1] % mod;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        scanf("%d", &d);
        change(1, 1, n, dfn[i], d);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            change(1, 1, n, dfn[x], y);
            continue;
        }
        node a = {}, b = {};
        while (top[x] != top[y])
        {
            if (dep[top[x]] > dep[top[y]])
            {
                a = join(a, readpath(x, top[x]));
                x = fa[top[x]];
            }
            else
            {
                b = join(readpath(top[y], y), b);
                y = fa[top[y]];
            }
        }
        printf("%d\n", join(join(a, readpath(x, y)), b).x);
    }
}
