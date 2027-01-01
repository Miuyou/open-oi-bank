#include <bits/stdc++.h>
using namespace std;
const int N = 390650, mod = 1000000007;
int m, d, a[5], g[N], p[5][N], pos[N], l, r;
void build()
{
    int base = 1, code = 0;
    for (int i = 1; i <= d; ++i)
        base *= m + 1;
    fill(pos, pos + base, -1);
    for (int i = 0;; ++i)
    {
        bool mark[5] = {};
        for (int j = 1; j <= m && a[j] <= i; ++j)
            mark[g[i - a[j]]] = 1;
        while (mark[g[i]])
            ++g[i];
        for (int j = 0; j <= m; ++j)
            p[j][i + 1] = p[j][i] + (g[i] == j);
        code = (code * (m + 1) + g[i]) % base;
        if (i + 1 < d)
            continue;
        r = i + 1 - d;
        if (pos[code] != -1)
        {
            l = pos[code];
            return;
        }
        pos[code] = r;
    }
}
long long count_pos(int x, long long t)
{
    if (t <= l)
        return p[x][t];
    t -= l;
    return t / (r - l) * (p[x][r] - p[x][l]) + p[x][l + t % (r - l)];
}
int main()
{
    int q;
    cin >> m >> q;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    d = a[m];
    build();
    while (q--)
    {
        long long x, y, ans = 0;
        cin >> x >> y;
        for (int i = 0; i <= m; ++i)
        {
            long long u = count_pos(i, x + 1) % mod, v = count_pos(i, y + 1) % mod;
            ans = (ans + u * v) % mod;
        }
        cout << ans << "\n";
    }
}
