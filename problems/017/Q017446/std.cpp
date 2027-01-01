#include <bits/stdc++.h>
using namespace std;
const int N = 1510, mod = 998244353;
int c[10][10];
long long f[N], g[N];
int main()
{
    int h, m;
    cin >> h >> m;
    for (int i = 0; i <= m; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
    }
    int pre = 1;
    long long ans = 1;
    for (int i = 1; i <= h; ++i)
    {
        int a, b;
        cin >> a >> b;
        f[0] = 1;
        for (int j = 1; j <= a; ++j)
            f[j] = 0;
        for (int u = 1; u <= pre; ++u)
        {
            for (int j = 0; j <= a; ++j)
                g[j] = 0;
            for (int j = 0; j < a; ++j)
            {
                if (!f[j])
                    continue;
                for (int d = 1; d <= m && j + d <= a; ++d)
                    if (b >> (d - 1) & 1)
                        g[j + d] = (g[j + d] + f[j] * c[m][d]) % mod;
            }
            copy(g, g + a + 1, f);
        }
        ans = ans * f[a] % mod;
        pre = a;
    }
    cout << ans;
}
