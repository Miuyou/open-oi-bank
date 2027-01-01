#include <bits/stdc++.h>
using namespace std;
const int M = 2010, mod = 1000000007;
int f[2][M][31], s[2][M];
int main()
{
    int n, m;
    cin >> n >> m;
    s[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int k, t = i % 2;
        cin >> k;
        fill(s[t], s[t] + m + 1, 0);
        for (int j = 0; j <= m; ++j)
            fill(f[t][j], f[t][j] + 31, 0);
        while (k--)
        {
            int x;
            cin >> x;
            for (int j = 0; j + x <= m; ++j)
            {
                int v = (s[1 - t][j] - f[1 - t][j][x] + mod) % mod;
                f[t][j + x][x] = (f[t][j + x][x] + v) % mod;
                s[t][j + x] = (s[t][j + x] + v) % mod;
            }
        }
    }
    cout << s[n % 2][m];
}
