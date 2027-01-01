#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct info
{
    int pre, suf, mx;
    long long cnt;
};
struct node
{
    int len, l, r;
    info f[2];
} t[4 * N];
int k;
bool tag[4 * N];
node join(node a, node b)
{
    node s;
    s.len = a.len + b.len;
    s.l = a.l;
    s.r = b.r;
    for (int d = 0; d < 2; ++d)
    {
        info x = a.f[d], y = b.f[d];
        info z = {x.pre, y.suf, max(x.mx, y.mx), x.cnt + y.cnt};
        bool ok = d ? (b.l + 1) % k == a.r : (a.r + 1) % k == b.l;
        if (ok)
        {
            z.cnt += 1LL * x.suf * y.pre;
            z.mx = max(z.mx, x.suf + y.pre);
            if (x.pre == a.len)
                z.pre += y.pre;
            if (y.suf == b.len)
                z.suf += x.suf;
        }
        s.f[d] = z;
    }
    return s;
}
void flip(int p)
{
    tag[p] = !tag[p];
    t[p].l = k - 1 - t[p].l;
    t[p].r = k - 1 - t[p].r;
    swap(t[p].f[0], t[p].f[1]);
}
void push(int p)
{
    if (tag[p])
    {
        flip(p * 2);
        flip(p * 2 + 1);
        tag[p] = false;
    }
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        cin >> x;
        t[p].len = 1;
        t[p].l = t[p].r = x;
        t[p].f[0] = t[p].f[1] = {1, 1, 1, 1};
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void update(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
    {
        flip(p);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (a <= mid)
        update(p * 2, l, mid, a, b);
    if (b > mid)
        update(p * 2 + 1, mid + 1, r, a, b);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[p];
    push(p);
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(p * 2, l, mid, a, b);
    if (a > mid)
        return query(p * 2 + 1, mid + 1, r, a, b);
    return join(query(p * 2, l, mid, a, b), query(p * 2 + 1, mid + 1, r, a, b));
}
int main()
{
    int n, q;
    cin >> n >> q >> k;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
            update(1, 1, n, l, r);
        else
        {
            info z = query(1, 1, n, l, r).f[0];
            cout << z.cnt << " " << z.mx << "\n";
        }
    }
}
