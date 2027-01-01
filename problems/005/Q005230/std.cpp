#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    int n, x, y, l, r, tag;
    long long s;
} tr[N * 4];
node merge(node u, node v)
{
    node z = {};
    z.n = u.n + v.n;
    z.x = u.x;
    z.y = v.y;
    z.l = u.l;
    z.r = v.r;
    z.s = u.s + v.s;
    if (u.y != v.x)
    {
        z.s += 1LL * u.r * v.l;
        if (u.l == u.n)
            z.l += v.l;
        if (v.r == v.n)
            z.r += u.r;
    }
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = {1, a[l], a[l], 1, 1, 0, 1};
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
}
void put(int p, long long d)
{
    node &z = tr[p];
    if (d == 1)
    {
        z.x ^= 1;
        z.y ^= 1;
        z.tag ^= 1;
    }
    else
    {
        z.tag = d;
        z.x = z.y = d - 2;
        z.l = z.r = 1;
        z.s = z.n;
    }
}
void push(int p)
{
    if (tr[p].tag)
    {
        put(p * 2, tr[p].tag);
        put(p * 2 + 1, tr[p].tag);
        tr[p].tag = 0;
    }
}
void change(int p, int l, int r, int x, int y, long long d)
{
    if (x <= l && r <= y)
    {
        put(p, d);
        return;
    }
    push(p);
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, y, d);
    if (y > m)
        change(p * 2 + 1, m + 1, r, x, y, d);
    tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
}
node get(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[p];
    push(p);
    int m = (l + r) / 2;
    if (y <= m)
        return get(p * 2, l, m, x, y);
    if (x > m)
        return get(p * 2 + 1, m + 1, r, x, y);
    return merge(get(p * 2, l, m, x, y), get(p * 2 + 1, m + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
    }
    build(1, 1, n);
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        if (t == 1)
            change(1, 1, n, x, y, 1);
        else if (t == 3)
        {
            int c;
            cin >> c;
            change(1, 1, n, x, y, c + 2);
        }
        else
            cout << get(1, 1, n, x, y).s << '\n';
    }
}
