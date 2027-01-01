#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], w[N], d[N];
struct node
{
    int mn, tag;
    long long s;
} t[4 * N];
void pull(int p)
{
    auto &x = t[p], &u = t[p * 2], &v = t[p * 2 + 1];
    x.mn = min(u.mn, v.mn);
    x.s = (u.mn == x.mn ? u.s : 0) + (v.mn == x.mn ? v.s : 0);
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p] = {d[l], 0, w[l]};
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    pull(p);
}
void apply(int p, int v)
{
    t[p].mn += v;
    t[p].tag += v;
}
void add(int p, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        apply(p, v);
        return;
    }
    if (t[p].tag)
    {
        apply(p * 2, t[p].tag);
        apply(p * 2 + 1, t[p].tag);
        t[p].tag = 0;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, y, v);
    if (y > m)
        add(p * 2 + 1, m + 1, r, x, y, v);
    pull(p);
}
void cover(int i, int v)
{
    if (i != a[i])
        add(1, 1, n - 1, min(i, a[i]), max(i, a[i]) - 1, v);
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++d[min(i, a[i])];
        --d[max(i, a[i])];
    }
    long long total = 0;
    for (int i = 1; i < n; ++i)
    {
        cin >> w[i];
        total += w[i];
        d[i] += d[i - 1];
    }
    build(1, 1, n - 1);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cover(x, -1);
        cover(y, -1);
        swap(a[x], a[y]);
        cover(x, 1);
        cover(y, 1);
        cout << total - (t[1].mn == 0 ? t[1].s : 0) << "\n";
    }
}
