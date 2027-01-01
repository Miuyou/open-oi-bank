#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    long long v, tag;
    int id;
} tr[N * 4];
node merge(node u, node v)
{
    node z = {};
    z = u.v <= v.v ? u : v;
    z.tag = 0;
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = {a[l], 0, l};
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
    z.v += d;
    z.tag += d;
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
            int d;
            cin >> d;
            if (x <= y)
                change(1, 1, n, x, y, d);
            else
            {
                change(1, 1, n, x, n, d);
                change(1, 1, n, 1, y, d);
            }
            continue;
        }
        node z = x <= y ? get(1, 1, n, x, y) : merge(get(1, 1, n, x, n), get(1, 1, n, 1, y));
        cout << z.v << ' ' << z.id << '\n';
    }
}
