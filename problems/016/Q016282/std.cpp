#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct part
{
    int x, y, u, v;
    void add(int z, int c)
    {
        if (!c)
            return;
        if (!u || z < x)
        {
            y = x;
            v = u;
            x = z;
            u = c;
        }
        else if (z == x)
            u += c;
        else if (!v || z < y)
        {
            y = z;
            v = c;
        }
        else if (z == y)
            v += c;
    }
    void join(part b)
    {
        add(b.x, b.u);
        add(b.y, b.v);
    }
};
struct node
{
    part lo, hi;
} t[4 * N];
node merge(node a, node b)
{
    a.lo.join(b.lo);
    a.hi.join(b.hi);
    return a;
}
node leaf(int x)
{
    node a = {};
    a.lo.add(x, 1);
    a.hi.add(-x, 1);
    return a;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        cin >> x;
        t[p] = leaf(x);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
void change(int p, int l, int r, int i, int x)
{
    if (l == r)
    {
        t[p] = leaf(x);
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(p * 2, l, m, i, x);
    else
        change(p * 2 + 1, m + 1, r, i, x);
    t[p] = merge(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    int m = (l + r) / 2;
    if (y <= m)
        return query(p * 2, l, m, x, y);
    if (x > m)
        return query(p * 2 + 1, m + 1, r, x, y);
    return merge(query(p * 2, l, m, x, y), query(p * 2 + 1, m + 1, r, x, y));
}
long long pairs(long long x)
{
    return x * (x - 1) / 2;
}
void answer(node a)
{
    auto [x, y, u, v] = a.lo;
    auto [p, q, s, two] = a.hi;
    if (!v)
    {
        cout << "-1 0\n";
        return;
    }
    if (y == -p)
    {
        long long cnt = pairs(u) + pairs(v);
        cout << (cnt ? 0 : -1) << " " << cnt << "\n";
        return;
    }
    int d = -p - y, e = -q - x;
    long long cnt = 0;
    if (d >= e)
        cnt += 1LL * v * s;
    if (e >= d)
        cnt += 1LL * u * two;
    cout << max(d, e) << " " << cnt << "\n";
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
            change(1, 1, n, x, y);
        else
            answer(query(1, 1, n, x, y));
    }
}
