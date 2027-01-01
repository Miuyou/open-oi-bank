#include <bits/stdc++.h>
using namespace std;
const int M = 256, mod = 1000000007;
int c[M][M], f[M], g[M];
int main()
{
    int n, m;
    cin >> n >> m;
    int lim = 1 << m;
    for (int x = 0; x < lim; ++x)
    {
        f[x] = 1;
        for (int y = 0; y < lim; ++y)
        {
            for (int j = 0; j + 1 < m; ++j)
            {
                int a = x >> j & 1, b = x >> (j + 1) & 1;
                int d = y >> j & 1, e = y >> (j + 1) & 1;
                int v = (a != b) + (b != e) + (e != d) + (d != a);
                c[x][y] = 3 * c[x][y] + v / 2;
            }
        }
    }
    for (int i = 1; i < n; ++i)
    {
        string s;
        cin >> s;
        int v = 0;
        for (char d : s)
            v = v * 3 + (d - '0') / 2;
        fill(g, g + lim, 0);
        for (int x = 0; x < lim; ++x)
        {
            for (int y = 0; y < lim; ++y)
                if (c[x][y] == v)
                    g[y] = (g[y] + f[x]) % mod;
        }
        copy(g, g + lim, f);
    }
    int ans = 0;
    for (int x = 0; x < lim; ++x)
        ans = (ans + f[x]) % mod;
    cout << ans;
}
