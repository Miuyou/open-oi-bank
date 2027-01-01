#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int len, l, r, pre, suf, mx;
    long long cnt;
} t[N * 4];
node merge(node a, node b)
{
    node c = {a.len + b.len, a.l, b.r, a.pre, b.suf, max(a.mx, b.mx), a.cnt + b.cnt};
    if (a.r < b.l)
    {
        c.cnt += 1LL * a.suf * b.pre;
        c.mx = max(c.mx, a.suf + b.pre);
        if (a.pre == a.len)
            c.pre += b.pre;
        if (b.suf == b.len)
            c.suf += a.suf;
    }
    return c;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int v;
        scanf("%d", &v);
        t[p] = {1, v, v, 1, 1, 1, 1};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void change(int p, int l, int r, int x, int v)
{
    if (l == r)
    {
        t[p].l = t[p].r = v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        change(p * 2, l, mid, x, v);
    else
        change(p * 2 + 1, mid + 1, r, x, v);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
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
    return merge(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
            change(1, 1, n, x, y);
        else
        {
            node a = query(1, 1, n, x, y);
            printf("%lld %d\n", a.cnt, a.mx);
        }
    }
}
