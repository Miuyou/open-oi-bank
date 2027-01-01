#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
struct node
{
    int k;
    long long s, l[2], r[2], ans;
} tr[N * 4];
const long long inf = 1LL << 60;
node val(int i)
{
    return {1, a[i], {-inf, a[i]}, {-inf, a[i]}, a[i]};
}
node merge(node u, node v)
{
    node z;
    z.k = u.k ^ v.k;
    z.s = u.s + v.s;
    z.ans = max(u.ans, v.ans);
    for (int i = 0; i < 2; ++i)
    {
        z.l[i] = max(u.l[i], u.s + v.l[i ^ u.k]);
        z.r[i] = max(v.r[i], v.s + u.r[i ^ v.k]);
        z.ans = max(z.ans, u.r[i] + v.l[i ^ 1]);
    }
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = val(l);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
}
void change(int p, int l, int r, int x)
{
    if (l == r)
    {
        tr[p] = val(l);
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x);
    else
        change(p * 2 + 1, m + 1, r, x);
    tr[p] = merge(tr[p * 2], tr[p * 2 + 1]);
}
node get(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[p];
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
        cin >> t;
        if (t == 1)
        {
            cin >> x;
            cin >> a[x];
            change(1, 1, n, x);
        }
        else
        {
            cin >> x >> y;
            node z = get(1, 1, n, x, y);
            cout << z.ans << '\n';
        }
    }
}
