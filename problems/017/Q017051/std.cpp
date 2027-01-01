#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2][2], g[2][2];
int main()
{
    int n, m, u, v, k;
    cin >> n >> m >> u >> v >> k;
    int r[2] = {u, n - u}, c[2] = {v, m - v};
    f[0][0] = 1;
    while (k--)
    {
        char ch;
        cin >> ch;
        memset(g, 0, sizeof(g));
        for (int a = 0; a < 2; ++a)
            for (int b = 0; b < 2; ++b)
            {
                if (!f[a][b])
                    continue;
                for (int x = 0; x < 2; ++x)
                    for (int y = 0; y < 2; ++y)
                    {
                        if (ch != '?' && ch - '0' != (x == y))
                            continue;
                        long long t = 1LL * f[a][b] * (r[x] - (a == x)) % mod;
                        g[x][y] = (g[x][y] + t * (c[y] - (b == y))) % mod;
                    }
            }
        memcpy(f, g, sizeof(f));
    }
    cout << (0LL + f[0][0] + f[0][1] + f[1][0] + f[1][1]) % mod;
}
