#include <bits/stdc++.h>
using namespace std;
const int N = 70010;
struct block
{
    int len, l, r, best;
};
block g[30][N];
int f[30][N];
block join(block a, block b)
{
    block c = {a.len + b.len, a.l, b.r, max({a.best, b.best, a.r + b.l})};
    if (a.l == a.len)
        c.l += b.l;
    if (b.r == b.len)
        c.r += a.r;
    return c;
}
int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[0][i];
        int x = s[i - 1] - '0';
        g[0][i] = {1, x, x, x};
    }
    for (int j = 1; j < 30; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int u = f[j - 1][i];
            f[j][i] = f[j - 1][u];
            g[j][i] = join(g[j - 1][i], g[j - 1][u]);
        }
    }
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        block ans = {};
        for (int j = 0; j < 30; ++j)
        {
            if (k >> j & 1)
            {
                ans = join(ans, g[j][x]);
                x = f[j][x];
            }
        }
        cout << ans.best << "\n";
    }
}
