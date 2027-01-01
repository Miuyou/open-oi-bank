#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    int x, y, u, v, tag;
} tr[N * 4];
node merge(node u, node v)
{
    node z = {};
    z.x = u.x + v.x;
    z.y = u.y + v.y;
    z.u = max(u.x + v.u, u.u + v.y);
    z.v = max(u.y + v.v, u.v + v.x);
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = {1 - a[l], a[l], 1, 1, 0};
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
    swap(z.x, z.y);
    swap(z.u, z.v);
    z.tag ^= d;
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
        {
            change(1, 1, n, x, y, 1);
            continue;
        }
        node z = get(1, 1, n, x, y);
        cout << z.x + z.y - z.u << '\n';
    }
}
