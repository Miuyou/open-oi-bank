#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    long long s, l, h;
} t[4 * N];
node join(node a, node b)
{
    return {a.s + b.s, min(a.l, a.s + b.l), max(a.h, a.s + b.h)};
}
node rev(node a)
{
    return {a.s, a.s - a.h, a.s - a.l};
}
node one(long long v)
{
    return {v, min(v, 0LL), max(v, 0LL)};
}
vector<int> e[N];
int n, a[N], fa[N], dep[N], sz[N], son[N], top[N], id[N], seq[N], tim;
void dfs(int x, int p)
{
    fa[x] = p;
    dep[x] = dep[p] + 1;
    sz[x] = 1;
    for (int y : e[x])
    {
        if (y == p)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    id[x] = ++tim;
    seq[tim] = x;
    if (son[x])
        split(son[x], h);
    for (int y : e[x])
        if (y != fa[x] && y != son[x])
            split(y, y);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = one(a[seq[l]]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void update(int p, int l, int r, int x)
{
    if (l == r)
    {
        t[p] = one(a[seq[l]]);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x);
    else
        update(p * 2 + 1, mid + 1, r, x);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return join(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
node path(int x, int y)
{
    node u = {}, v = {};
    while (top[x] != top[y])
    {
        if (dep[top[x]] >= dep[top[y]])
        {
            u = join(u, rev(query(1, 1, n, id[top[x]], id[x])));
            x = fa[top[x]];
        }
        else
        {
            v = join(query(1, 1, n, id[top[y]], id[y]), v);
            y = fa[top[y]];
        }
    }
    if (dep[x] >= dep[y])
        u = join(u, rev(query(1, 1, n, id[y], id[x])));
    else
        u = join(u, query(1, 1, n, id[x], id[y]));
    return join(u, v);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1, 0);
    split(1, 1);
    build(1, 1, n);
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i;
            cin >> i >> a[i];
            update(1, 1, n, id[i]);
        }
        else
        {
            int x, y;
            long long c;
            cin >> x >> y >> c;
            node z = path(x, y);
            long long l = -z.l, r = c - z.h;
            if (l > r)
                cout << "-1 0\n";
            else
                cout << l << " " << r - l + 1 << "\n";
        }
    }
}
