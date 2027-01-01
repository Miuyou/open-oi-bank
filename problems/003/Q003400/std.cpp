#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[105][2], g[105][2];
char s[10005];
int main()
{
    int m;
    cin >> s >> m;
    f[0][1] = 1;
    for (int i = 0; s[i]; ++i)
    {
        int x = s[i] - '0';
        memset(g, 0, sizeof g);
        for (int r = 0; r < m; ++r)
        {
            for (int t = 0; t < 2; ++t)
            {
                int hi = t ? x : 9;
                for (int d = 0; d <= hi; ++d)
                {
                    int &v = g[(r + d) % m][t && d == x];
                    v += f[r][t];
                    if (v >= mod)
                        v -= mod;
                }
            }
        }
        memcpy(f, g, sizeof f);
    }
    cout << ((f[0][0] + f[0][1]) % mod + mod - 1) % mod;
}
