#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int n, fa[N], d[N], sz[N], son[N], top[N], dfn[N], tim;
vector<int> v[N];
void dfs(int x)
{
    d[x] = d[fa[x]] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    dfn[x] = ++tim;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
struct node
{
    int l, r, pre, suf, mx, len;
};
node t[N * 4];
int a[N], id[N], tag[N * 4];
node rev(node x)
{
    swap(x.l, x.r);
    swap(x.pre, x.suf);
    return x;
}
node join(node x, node y)
{
    if (!x.len)
        return y;
    if (!y.len)
        return x;
    node z = {x.l, y.r, x.pre, y.suf, max(x.mx, y.mx), x.len + y.len};
    if (x.r == y.l)
    {
        z.mx = max(z.mx, x.suf + y.pre);
        if (x.pre == x.len)
            z.pre += y.pre;
        if (y.suf == y.len)
            z.suf += x.suf;
    }
    return z;
}
void cover(int p, int c)
{
    int len = t[p].len;
    t[p] = {c, c, len, len, len, len};
    tag[p] = c;
}
void down(int p)
{
    if (!tag[p])
        return;
    cover(p * 2, tag[p]);
    cover(p * 2 + 1, tag[p]);
    tag[p] = 0;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p].len = 1;
        cover(p, a[id[l]]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void set_color(int p, int l, int r, int L, int R, int c)
{
    if (L <= l && r <= R)
    {
        cover(p, c);
        return;
    }
    down(p);
    int mid = (l + r) / 2;
    if (L <= mid)
        set_color(p * 2, l, mid, L, R, c);
    if (R > mid)
        set_color(p * 2 + 1, mid + 1, r, L, R, c);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int L, int R)
{
    if (L <= l && r <= R)
        return t[p];
    down(p);
    int mid = (l + r) / 2;
    if (R <= mid)
        return query(p * 2, l, mid, L, R);
    if (L > mid)
        return query(p * 2 + 1, mid + 1, r, L, R);
    return join(query(p * 2, l, mid, L, R), query(p * 2 + 1, mid + 1, r, L, R));
}
void change(int x, int y, int c)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        set_color(1, 1, n, dfn[top[x]], dfn[x], c);
        x = fa[top[x]];
    }
    if (d[x] < d[y])
        swap(x, y);
    set_color(1, 1, n, dfn[y], dfn[x], c);
}
int solve(int x, int y)
{
    node l = {}, r = {};
    while (top[x] != top[y])
    {
        if (d[top[x]] >= d[top[y]])
        {
            l = join(l, rev(query(1, 1, n, dfn[top[x]], dfn[x])));
            x = fa[top[x]];
        }
        else
        {
            r = join(query(1, 1, n, dfn[top[y]], dfn[y]), r);
            y = fa[top[y]];
        }
    }
    if (d[x] > d[y])
        l = join(l, rev(query(1, 1, n, dfn[y], dfn[x])));
    else
        l = join(l, query(1, 1, n, dfn[x], dfn[y]));
    return join(l, r).mx;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    for (int i = 1; i <= n; ++i)
        id[dfn[i]] = i;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y, c;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            scanf("%d", &c);
            change(x, y, c);
        }
        else
            printf("%d\n", solve(x, y));
    }
}
