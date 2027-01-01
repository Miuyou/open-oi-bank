#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct node
{
    long long d, l, r;
    long long get(long long x) const
    {
        return min(r, max(l, x + d));
    }
} tr[N * 4];
node join(node a, node b)
{
    return {a.d + b.d, b.get(a.l), b.get(a.r)};
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        cin >> tr[u].d >> tr[u].l >> tr[u].r;
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
void change(int u, int l, int r, int i, node a)
{
    if (l == r)
    {
        tr[u] = a;
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(u * 2, l, m, i, a);
    else
        change(u * 2 + 1, m + 1, r, i, a);
    tr[u] = join(tr[u * 2], tr[u * 2 + 1]);
}
long long query(int u, int l, int r, int a, int b, long long x)
{
    if (a <= l && r <= b)
        return tr[u].get(x);
    int m = (l + r) / 2;
    if (a <= m)
        x = query(u * 2, l, m, a, b, x);
    if (b > m)
        x = query(u * 2 + 1, m + 1, r, a, b, x);
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, i;
        cin >> op >> i;
        if (op == 1)
        {
            node x;
            cin >> x.d >> x.l >> x.r;
            change(1, 1, n, i, x);
        }
        else
        {
            int j, x;
            cin >> j >> x;
            cout << query(1, 1, n, i, j, x) << "\n";
        }
    }
}
