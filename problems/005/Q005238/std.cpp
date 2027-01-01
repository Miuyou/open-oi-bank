#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int n, q, c[N], a[N], mn[N * 4], tag[N * 4];
void build(int p, int l, int r)
{
    if (l == r)
    {
        mn[p] = c[l] - l;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]);
}
void add(int p, int l, int r, int x, int d)
{
    if (x <= l)
    {
        mn[p] += d;
        tag[p] += d;
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        add(p * 2, l, m, x, d);
    add(p * 2 + 1, m + 1, r, x, d);
    mn[p] = min(mn[p * 2], mn[p * 2 + 1]) + tag[p];
}
int get(int p, int l, int r, int k)
{
    if (l == r)
        return l;
    int m = (l + r) / 2;
    k -= tag[p];
    if (mn[p * 2] <= k)
        return get(p * 2, l, m, k);
    return get(p * 2 + 1, m + 1, r, k);
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++c[a[i]];
    }
    for (int i = 1; i <= 2 * n; ++i)
        c[i] += c[i - 1];
    build(1, 0, 2 * n);
    while (q--)
    {
        int i, x, s;
        cin >> i >> x >> s;
        add(1, 0, 2 * n, a[i], -1);
        add(1, 0, 2 * n, x, 1);
        a[i] = x;
        cout << get(1, 0, 2 * n, -s) - s << '\n';
    }
}
