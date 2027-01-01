#include <bits/stdc++.h>
using namespace std;
const int N = 1210, mod = 1000000007;
int f[2][N][16];
int main()
{
    int n;
    string s, a[2];
    cin >> n >> s >> a[0] >> a[1];
    f[0][0][3] = 1;
    for (int t = 0; t < 2 * n; ++t)
    {
        int u = t & 1, v = u ^ 1;
        memset(f[v], 0, sizeof(f[v]));
        for (int i = max(0, t - n); i <= min(n, t); ++i)
        {
            for (int b = 0; b < 16; ++b)
                if (f[u][i][b])
                {
                    for (int j = 0; j < 2; ++j)
                    {
                        int p = j ? t - i : i, h = b;
                        if (p == n)
                            continue;
                        if (b >> j & 1)
                        {
                            if (s[t] > a[j][p])
                                continue;
                            if (s[t] < a[j][p])
                                h ^= 1 << j;
                        }
                        if (s[t] != '0')
                            h |= 1 << (j + 2);
                        int k = i + (j == 0);
                        f[v][k][h] = (f[v][k][h] + f[u][i][b]) % mod;
                    }
                }
        }
    }
    int ans = 0;
    for (int b = 12; b < 16; ++b)
        ans = (ans + f[0][n][b]) % mod;
    cout << ans;
}
