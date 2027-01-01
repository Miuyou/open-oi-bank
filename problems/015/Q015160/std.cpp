#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
using ll = long long;
ll d[N];
struct Node
{
    int n, l, r, pre, suf;
    ll cnt;
};
Node a[N * 4];
Node join(Node x, Node y)
{
    Node z = {x.n + y.n, x.l, y.r, x.pre, y.suf, x.cnt + y.cnt};
    if (x.r * y.l < 0)
    {
        z.cnt += 1LL * x.suf * y.pre;
        if (x.pre == x.n)
            z.pre += y.pre;
        if (y.suf == y.n)
            z.suf += x.suf;
    }
    return z;
}
void change(int p, int l, int r, int i)
{
    if (l == r)
    {
        int t = (d[l] > 0) - (d[l] < 0);
        a[p] = {1, t, t, abs(t), abs(t), 0};
        return;
    }
    int m = (l + r) / 2;
    if (!i || i <= m)
        change(p * 2, l, m, i);
    if (!i || i > m)
        change(p * 2 + 1, m + 1, r, i);
    a[p] = join(a[p * 2], a[p * 2 + 1]);
}
Node query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return a[p];
    int m = (l + r) / 2;
    if (y <= m)
        return query(p * 2, l, m, x, y);
    if (x > m)
        return query(p * 2 + 1, m + 1, r, x, y);
    return join(query(p * 2, l, m, x, y), query(p * 2 + 1, m + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    ll last = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        cin >> x;
        if (i > 1)
            d[i - 1] = x - last;
        last = x;
    }
    if (n > 1)
        change(1, 1, n - 1, 0);
    while (q--)
    {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1)
        {
            ll x;
            cin >> x;
            if (l > 1)
            {
                d[l - 1] += x;
                change(1, 1, n - 1, l - 1);
            }
            if (r < n)
            {
                d[r] -= x;
                change(1, 1, n - 1, r);
            }
        }
        else if (r - l < 2)
            cout << 0 << "\n";
        else
            cout << query(1, 1, n - 1, l, r - 1).cnt << "\n";
    }
}
