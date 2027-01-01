#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
const long long inf = 1LL << 60;
struct node
{
    long long a, b, x, y;
    bool rev;
} tr[N * 4];
node merge(node u, node v)
{
    node z = {};
    z.a = max(u.a, v.a);
    z.b = max(u.b, v.b);
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = {a[l], b[l], 0, 0, 0};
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
    if (d == inf)
    {
        swap(z.a, z.b);
        swap(z.x, z.y);
        z.rev ^= 1;
    }
    else
    {
        z.a += d;
        z.x += d;
    }
}
void push(int p)
{
    node &z = tr[p];
    if (z.rev)
    {
        put(p * 2, inf);
        put(p * 2 + 1, inf);
        z.rev = 0;
    }
    for (int i = p * 2; i <= p * 2 + 1; ++i)
    {
        tr[i].a += z.x;
        tr[i].x += z.x;
        tr[i].b += z.y;
        tr[i].y += z.y;
    }
    z.x = z.y = 0;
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
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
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
            change(1, 1, n, x, y, d);
        }
        else if (t == 3)
            change(1, 1, n, x, y, inf);
        else
            cout << get(1, 1, n, x, y).a << '\n';
    }
}
