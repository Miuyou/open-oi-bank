#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int f[40][10], g[40][10], sum[40];
int main()
{
    string s;
    int m, t;
    cin >> s >> m >> t;
    sum[0] = 1;
    for (char c : s)
    {
        memset(g, 0, sizeof g);
        for (int r = 0; r < m; ++r)
            for (int d = 0; d <= 9; ++d)
                if (c == '?' || c - '0' == d)
                {
                    int x = (10 * r + d) % m, w = (sum[r] - f[r][d] + mod) % mod;
                    g[x][d] = (g[x][d] + w) % mod;
                }
        for (int r = 0; r < m; ++r)
        {
            sum[r] = 0;
            for (int d = 0; d < 10; ++d)
            {
                f[r][d] = g[r][d];
                sum[r] = (sum[r] + g[r][d]) % mod;
            }
        }
    }
    cout << sum[t];
}
