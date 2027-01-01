#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    int l, r, lo, hi, cnt;
    long long sum;
} t[4 * N];
int tag[4 * N];
node one(int x)
{
    return {x, x, x, x, 0, 0};
}
node join(node a, node b)
{
    int d = max(0, a.r - b.l);
    return {a.l, b.r, min(a.lo, b.lo), max(a.hi, b.hi), a.cnt + b.cnt + (d > 0), a.sum + b.sum + d};
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int x;
        cin >> x;
        t[p] = one(x);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
void add(int p, int x)
{
    t[p].l += x;
    t[p].r += x;
    t[p].lo += x;
    t[p].hi += x;
    tag[p] += x;
}
void push(int p)
{
    if (t[p].lo == t[p].hi)
    {
        t[p * 2] = t[p * 2 + 1] = one(t[p].lo);
        tag[p * 2] = tag[p * 2 + 1] = 0;
    }
    else if (tag[p])
    {
        add(p * 2, tag[p]);
        add(p * 2 + 1, tag[p]);
    }
    tag[p] = 0;
}
void update(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y && t[p].hi - t[p].lo <= 1)
    {
        int a = (t[p].lo + v) / 2, b = (t[p].hi + v) / 2;
        if (a == b)
        {
            t[p] = one(a);
            tag[p] = 0;
        }
        else
            add(p, a - t[p].lo);
        return;
    }
    push(p);
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x, y, v);
    if (y > mid)
        update(p * 2 + 1, mid + 1, r, x, y, v);
    t[p] = join(t[p * 2], t[p * 2 + 1]);
}
node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return t[p];
    push(p);
    int mid = (l + r) / 2;
    if (y <= mid)
        return query(p * 2, l, mid, x, y);
    if (x > mid)
        return query(p * 2 + 1, mid + 1, r, x, y);
    return join(query(p * 2, l, mid, x, y), query(p * 2 + 1, mid + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r, x;
        cin >> op >> l >> r;
        if (op == 1)
        {
            cin >> x;
            update(1, 1, n, l, r, x);
        }
        else
        {
            node a = query(1, 1, n, l, r);
            cout << a.cnt << " " << a.sum << "\n";
        }
    }
}
