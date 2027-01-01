#include <bits/stdc++.h>
using namespace std;
char s[5];
long long f[20][11][2], g[20][11][2];
long long calc(long long x)
{
    int a[20], n = 0;
    while (x)
    {
        a[++n] = x % 10;
        x /= 10;
    }
    memset(f, 0, sizeof f);
    memset(g, 0, sizeof g);
    f[0][10][1] = 1;
    for (int i = 0; i < n; ++i)
    {
        int v = a[n - i];
        for (int p = 0; p <= 10; ++p)
        {
            for (int t = 0; t < 2; ++t)
            {
                int hi = t ? v : 9;
                for (int d = 0; d <= hi; ++d)
                {
                    int q = p == 10 && !d ? 10 : d;
                    int w = t && d == v;
                    f[i + 1][q][w] += f[i][p][t];
                    g[i + 1][q][w] += g[i][p][t];
                    if (p == s[0] - '0' && d == s[1] - '0')
                        g[i + 1][q][w] += f[i][p][t];
                }
            }
        }
    }
    long long ans = 0;
    for (int i = 0; i <= 10; ++i)
        ans += g[n][i][0] + g[n][i][1];
    return ans;
}
int main()
{
    long long l, r;
    cin >> l >> r >> s;
    cout << calc(r) - calc(l - 1);
}
