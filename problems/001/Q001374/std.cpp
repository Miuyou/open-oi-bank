#include <bits/stdc++.h>
using namespace std;
struct Gate
{
    int a, b;
} tree[800005];

int moveTo(Gate g, int x)
{
    return min(g.b, max(g.a, x));
}
void pull(int u)
{
    Gate l = tree[u * 2], r = tree[u * 2 + 1];
    tree[u] = {moveTo(r, l.a), moveTo(r, l.b)};
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        cin >> tree[u].a >> tree[u].b;
        return;
    }
    int mid = (l + r) / 2;
    build(u * 2, l, mid);
    build(u * 2 + 1, mid + 1, r);
    pull(u);
}
void change(int u, int l, int r, int p, Gate v)
{
    if (l == r)
    {
        tree[u] = v;
        return;
    }
    int mid = (l + r) / 2;
    if (p <= mid)
        change(u * 2, l, mid, p, v);
    else
        change(u * 2 + 1, mid + 1, r, p, v);
    pull(u);
}
int query(int u, int l, int r, int a, int b, int x)
{
    if (a <= l && r <= b)
        return moveTo(tree[u], x);
    int mid = (l + r) / 2;
    if (a <= mid)
        x = query(u * 2, l, mid, a, b, x);
    if (b > mid)
        x = query(u * 2 + 1, mid + 1, r, a, b, x);
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        char c;
        int a, b, x;
        cin >> c >> a >> b >> x;
        if (c == 'Q')
            cout << query(1, 1, n, a, b, x) << '\n';
        else
            change(1, 1, n, a, {b, x});
    }
}
