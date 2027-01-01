#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[10][10][2], g[10][10][2];
int main()
{
    string s;
    cin >> s;
    f[0][0][0] = 1;
    for (char ch : s)
    {
        int d = ch - '0';
        memset(g, 0, sizeof(g));
        for (int a = 0; a <= 9; ++a)
        {
            for (int b = 0; b <= 9; ++b)
            {
                for (int u = 0; u <= 1; ++u)
                    if (f[a][b][u])
                    {
                        for (int p = 0; p < (a ? a : 10); ++p)
                        {
                            for (int v = 0; v <= 1; ++v)
                            {
                                int q = d + 10 * u - p - v;
                                if (q < 0 || q >= 10 || (b && q >= b))
                                    continue;
                                int x = a ? a : p, y = b ? b : q;
                                g[x][y][v] = (g[x][y][v] + f[a][b][u]) % mod;
                            }
                        }
                    }
            }
        }
        memcpy(f, g, sizeof(f));
    }
    int ans = 0;
    for (int a = 1; a <= 9; ++a)
    {
        for (int b = 1; b <= 9; ++b)
            ans = (ans + f[a][b][0]) % mod;
    }
    cout << ans;
}
