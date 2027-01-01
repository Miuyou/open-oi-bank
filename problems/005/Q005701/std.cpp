#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ori[N], n, q, tot, fa[N], dep[N], son[N], sz[N], top[N], dfn[N];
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
    ori[tot] = x;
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

int c[N * 4], tag[N * 4], a[N];
long long s[N * 4], sum[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        sum[p] = a[ori[l]];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    sum[p] = sum[p * 2] + sum[p * 2 + 1];
}
void setall(int p, int len, int x)
{
    c[p] = x * len;
    s[p] = x * sum[p];
    tag[p] = x;
}
void change(int p, int l, int r, int x, int y, int z)
{
    if (x <= l && r <= y)
    {
        setall(p, r - l + 1, z);
        return;
    }
    int m = (l + r) / 2;
    if (tag[p] != -1)
    {
        setall(p * 2, m - l + 1, tag[p]);
        setall(p * 2 + 1, r - m, tag[p]);
        tag[p] = -1;
    }
    if (x <= m)
        change(p * 2, l, m, x, y, z);
    if (y > m)
        change(p * 2 + 1, m + 1, r, x, y, z);
    c[p] = c[p * 2] + c[p * 2 + 1];
    s[p] = s[p * 2] + s[p * 2 + 1];
}
int main()
{
    init();
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    build(1, 1, n);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        int t = c[1];
        long long w = s[1];
        if (!op)
            change(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, 0);
        else
            while (x)
            {
                change(1, 1, n, dfn[top[x]], dfn[x], 1);
                x = fa[top[x]];
            }
        printf("%d %lld\n", abs(t - c[1]), abs(w - s[1]));
    }
}
