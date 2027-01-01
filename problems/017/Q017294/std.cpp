#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int d[N], l[N], r[N], f[N][2], s[N][2];
char a[N];
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int j = 1; j <= m; ++j)
    {
        cin >> d[j];
        r[j] = n;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (a[j] == 'B')
                l[j] = max(l[j], i);
            if (a[j] == 'W')
                r[j] = min(r[j], i - 1);
        }
    }
    for (int i = l[1]; i <= r[1]; ++i)
        f[i][i % 2] = 1;
    for (int j = 2; j <= m; ++j)
    {
        for (int i = 0; i <= n; ++i)
        {
            for (int p = 0; p < 2; ++p)
            {
                s[i + 1][p] = (s[i][p] + f[i][p]) % mod;
                f[i][p] = 0;
            }
        }
        for (int h = l[j]; h <= r[j]; ++h)
        {
            int x = max(0, h - d[j]), y = min(n, h + d[j]);
            for (int p = 0; p < 2; ++p)
                f[h][(p + h) % 2] = (s[y + 1][p] - s[x][p] + mod) % mod;
        }
    }
    int ans = 0;
    for (int i = 0; i <= n; ++i)
        ans = (ans + f[i][t]) % mod;
    cout << ans;
}
