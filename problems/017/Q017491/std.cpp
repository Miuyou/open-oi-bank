#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    long long c, b;
} tr[N * 4];
vector<int> e[N];
int n, p[N], sz[N], son[N], top[N], dfn[N], id[N], last[N], tot;
long long a[N], b[N], c[N], f[N];
void dfs(int x, int h)
{
    top[x] = h;
    id[dfn[x] = ++tot] = x;
    if (son[x])
        dfs(son[x], h);
    else
        last[h] = dfn[x];
    for (int y : e[x])
        if (y != son[x])
            dfs(y, y);
}
node join(node x, node y)
{
    return {x.c + y.c, min(x.b, x.c + y.b)};
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        int x = id[l];
        tr[u] = {c[x], b[x]};
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
void change(int u, int l, int r, int x)
{
    if (l == r)
    {
        tr[u] = {c[x], b[x]};
        return;
    }
    int m = (l + r) / 2;
    if (dfn[x] <= m)
        change(u * 2, l, m, x);
    else
        change(u * 2 + 1, m + 1, r, x);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
node query(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[u];
    int m = (l + r) / 2;
    if (y <= m)
        return query(u * 2, l, m, x, y);
    if (x > m)
        return query(u * 2 + 1, m + 1, r, x, y);
    return join(query(u * 2, l, m, x, y), query(u * 2 + 1, m + 1, r, x, y));
}
long long get(int h)
{
    node z = query(1, 1, n, dfn[h], last[h]);
    return min(z.c, z.b);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i] >> a[i] >> b[i];
        if (p[i])
            e[p[i]].push_back(i);
    }
    for (int x = n; x >= 1; --x)
    {
        sz[x] = 1;
        c[x] = a[x];
        for (int y : e[x])
        {
            sz[x] += sz[y];
            c[x] += f[y];
            if (sz[y] > sz[son[x]])
                son[x] = y;
        }
        f[x] = min(b[x], c[x]);
        c[x] -= f[son[x]];
    }
    dfs(1, 1);
    build(1, 1, n);
    while (q--)
    {
        int x, v, w;
        cin >> x >> v >> w;
        c[x] += v - a[x];
        a[x] = v;
        b[x] = w;
        while (x)
        {
            int h = top[x];
            long long old = get(h);
            change(1, 1, n, x);
            long long delta = get(h) - old;
            x = p[h];
            if (!x || !delta)
                break;
            c[x] += delta;
        }
        cout << get(1) << "\n";
    }
}
