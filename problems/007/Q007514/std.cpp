#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, q, p[N], d[N], sz[N], son[N], top[N], dfn[N], rev[N], tim;
long long a[N];
struct Node
{
    long long s, l, r, b;
};
Node tr[N * 4];
Node merge(Node x, Node y)
{
    return {x.s + y.s, max(x.l, x.s + y.l), max(y.r, y.s + x.r), max({x.b, y.b, x.r + y.l})};
}
Node flip(Node x)
{
    swap(x.l, x.r);
    return x;
}
Node make(long long w)
{
    long long t = max(0LL, w);
    return {w, t, t, t};
}
void build(int x, int l, int r)
{
    if (l == r)
    {
        tr[x] = make(a[rev[l]]);
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    tr[x] = merge(tr[x * 2], tr[x * 2 + 1]);
}
void update(int x, int l, int r, int pos, long long w)
{
    if (l == r)
    {
        tr[x] = make(w);
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        update(x * 2, l, mid, pos, w);
    else
        update(x * 2 + 1, mid + 1, r, pos, w);
    tr[x] = merge(tr[x * 2], tr[x * 2 + 1]);
}
Node query(int x, int l, int r, int ql, int qr)
{
    if (ql <= l && r <= qr)
        return tr[x];
    int mid = (l + r) / 2;
    if (qr <= mid)
        return query(x * 2, l, mid, ql, qr);
    if (ql > mid)
        return query(x * 2 + 1, mid + 1, r, ql, qr);
    return merge(query(x * 2, l, mid, ql, qr), query(x * 2 + 1, mid + 1, r, ql, qr));
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        d[i] = d[p[i]] + 1;
    }
    for (int i = n; i >= 1; --i)
    {
        ++sz[i];
        sz[p[i]] += sz[i];
        if (sz[i] > sz[son[p[i]]])
            son[p[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
        if (!p[i] || son[p[i]] != i)
            for (int u = i; u; u = son[u])
            {
                top[u] = i;
                dfn[u] = ++tim;
                rev[tim] = u;
            }
    build(1, 1, n);
    while (q--)
    {
        int op, u;
        long long w;
        cin >> op >> u >> w;
        if (op == 1)
        {
            update(1, 1, n, dfn[u], w);
            continue;
        }
        int v = w;
        Node left = {0, 0, 0, 0}, right = {0, 0, 0, 0};
        while (top[u] != top[v])
        {
            if (d[top[u]] >= d[top[v]])
            {
                left = merge(left, flip(query(1, 1, n, dfn[top[u]], dfn[u])));
                u = p[top[u]];
            }
            else
            {
                right = merge(query(1, 1, n, dfn[top[v]], dfn[v]), right);
                v = p[top[v]];
            }
        }
        if (d[u] >= d[v])
            left = merge(left, flip(query(1, 1, n, dfn[v], dfn[u])));
        else
            left = merge(left, query(1, 1, n, dfn[u], dfn[v]));
        cout << merge(left, right).b << '\n';
    }
}
