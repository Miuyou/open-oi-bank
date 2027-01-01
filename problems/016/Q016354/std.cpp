#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 17;
struct node
{
    int len, pre, suf, best, cnt;
} f[18][N];
node join(node a, node b)
{
    node c = {a.len + b.len, a.pre, b.suf, max(a.best, b.best), 0};
    if (a.pre == a.len)
        c.pre += b.pre;
    if (b.suf == b.len)
        c.suf += a.suf;
    if (a.suf && b.pre)
        c.best = max(c.best, a.suf + b.pre);
    if (c.best == a.best)
        c.cnt += a.cnt;
    if (c.best == b.best)
        c.cnt += b.cnt;
    if (a.suf && b.pre && c.best == a.suf + b.pre)
        ++c.cnt;
    return c;
}
node query(int h, int p, int x, int l, int r)
{
    if (!l && r == (1 << h) - 1)
        return f[h][p + x];
    int m = 1 << (h - 1), a = p, b = p + m;
    if (x & m)
        swap(a, b);
    x &= m - 1;
    if (r < m)
        return query(h - 1, a, x, l, r);
    if (l >= m)
        return query(h - 1, b, x, l - m, r - m);
    return join(query(h - 1, a, x, l, m - 1), query(h - 1, b, x, 0, r - m));
}
int main()
{
    int k, q;
    string s;
    cin >> k >> q >> s;
    int n = 1 << k;
    for (int i = 0; i < n; ++i)
    {
        int v = s[i] - '0';
        f[0][i] = {1, v, v, v, v};
    }
    for (int h = 1; h <= k; ++h)
    {
        int m = 1 << (h - 1);
        for (int i = 0; i < n; i += m * 2)
        {
            for (int j = 0; j < m; ++j)
            {
                node a = f[h - 1][i + j], b = f[h - 1][i + m + j];
                f[h][i + j] = join(a, b);
                f[h][i + m + j] = join(b, a);
            }
        }
    }
    while (q--)
    {
        int x, l, r;
        cin >> x >> l >> r;
        node a = query(k, 0, x, l, r);
        cout << a.best << " " << a.cnt << "\n";
    }
}
