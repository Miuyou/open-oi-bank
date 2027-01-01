#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long c[2][11][2], f[2][11][2];
int main()
{
    string s;
    cin >> s;
    int u = 0;
    c[u][10][1] = 1;
    for (char ch : s)
    {
        int v = u ^ 1;
        memset(c[v], 0, sizeof(c[v]));
        memset(f[v], 0, sizeof(f[v]));
        for (int p = 0; p <= 10; ++p)
        {
            for (int t = 0; t < 2; ++t)
            {
                int h = t ? ch - '0' : 9;
                for (int d = 0; d <= h; ++d)
                {
                    int q = (p == 10 && d == 0) ? 10 : d, b = t && d == h;
                    long long x = c[u][p][t], y = f[u][p][t];
                    if (q != p)
                        y = 10 * y + d * x;
                    c[v][q][b] = (c[v][q][b] + x) % mod;
                    f[v][q][b] = (f[v][q][b] + y) % mod;
                }
            }
        }
        u ^= 1;
    }
    long long ans = 0;
    for (int p = 0; p < 10; ++p)
        ans += f[u][p][0] + f[u][p][1];
    cout << ans % mod;
}
