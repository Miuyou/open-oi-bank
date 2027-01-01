#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int s, pre[2], suf[2];
    long long cnt[2];
} t[N * 4];
node make(int v)
{
    node a = {};
    a.s = v == 0 ? -1 : (v < 0);
    if (v)
        a.pre[a.s] = a.suf[a.s] = a.cnt[a.s] = 1;
    return a;
}
node merge(node a, node b)
{
    node c = {};
    c.s = (a.s < 0 || b.s < 0) ? -1 : (a.s ^ b.s);
    for (int i = 0; i < 2; ++i)
    {
        c.pre[i] += a.pre[i];
        c.suf[i] += b.suf[i];
        if (a.s >= 0)
            c.pre[i ^ a.s] += b.pre[i];
        if (b.s >= 0)
            c.suf[i ^ b.s] += a.suf[i];
        c.cnt[i] += a.cnt[i] + b.cnt[i];
        for (int j = 0; j < 2; ++j)
            c.cnt[i ^ j] += 1LL * a.suf[i] * b.pre[j];
    }
    return c;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        scanf("%d", &x);
        t[p] = make(x);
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
        t[p] = make(v);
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
            printf("%lld %lld\n", a.cnt[0], a.cnt[1]);
        }
    }
}
