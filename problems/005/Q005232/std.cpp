#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    int c[20], tag;
} tr[N * 4];
node merge(node u, node v)
{
    node z = {};
    for (int i = 0; i < 20; ++i)
        z.c[i] = u.c[i] + v.c[i];
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        for (int i = 0; i < 20; ++i)
            tr[p].c[i] = a[l] >> i & 1;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
}
void put(int p, int l, int r, long long d)
{
    node &z = tr[p];
    z.tag ^= d;
    for (int i = 0; i < 20; ++i)
        if (d >> i & 1)
            z.c[i] = r - l + 1 - z.c[i];
}
void push(int p, int l, int r)
{
    int m = (l + r) / 2;
    if (tr[p].tag)
    {
        put(p * 2, l, m, tr[p].tag);
        put(p * 2 + 1, m + 1, r, tr[p].tag);
        tr[p].tag = 0;
    }
}
void change(int p, int l, int r, int x, int y, long long d)
{
    if (x <= l && r <= y)
    {
        put(p, l, r, d);
        return;
    }
    push(p, l, r);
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
    push(p, l, r);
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
            change(1, 1, n, x, y, d);
            continue;
        }
        node z = get(1, 1, n, x, y);
        long long ans = 0;
        for (int i = 0; i < 20; ++i)
            ans += (1LL << i) * z.c[i] * (y - x + 1 - z.c[i]);
        cout << ans << '\n';
    }
}
