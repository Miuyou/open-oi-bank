#include <bits/stdc++.h>
using namespace std;
const int N = 25;
int g[N], id[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        --x;
        --y;
        g[x] |= 1 << y;
        g[y] |= 1 << x;
        id[x][y] = id[y][x] = i;
    }
    if (n == 2)
    {
        cout << "2\n1";
        return 0;
    }
    int all = (1 << n) - 1, best = n, ans = all;
    for (int s = 1; s <= all; ++s)
    {
        int cnt = __builtin_popcount(s);
        if (cnt >= best)
            continue;
        int q = s & -s, seen = q, cover = s;
        while (q)
        {
            int x = __builtin_ctz(q);
            q &= q - 1;
            cover |= g[x];
            q |= g[x] & s & ~seen;
            seen |= g[x] & s;
        }
        if (seen == s && cover == all)
        {
            ans = s;
            best = cnt;
        }
    }
    cout << n - best << "\n";
    int q = ans & -ans, seen = q;
    while (q)
    {
        int x = __builtin_ctz(q);
        q &= q - 1;
        int t = g[x] & ~seen;
        seen |= t;
        q |= t & ans;
        while (t)
        {
            int y = __builtin_ctz(t);
            cout << id[x][y] << " ";
            t &= t - 1;
        }
    }
}
