#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long c[205][205], f[205], g[205];
int main()
{
    int n, m;
    cin >> n >> m;
    c[0][0] = 1;
    f[0] = 1;
    for (int i = 1; i <= m; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
    }
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        fill(g, g + m + 1, 0LL);
        for (int j = 0; j <= m; ++j)
        {
            for (int x = max(b, a - j); x <= min(a, m - j); ++x)
            {
                long long ways = c[m - j][x] * c[j][a - x] % mod;
                g[j + x] = (g[j + x] + f[j] * ways) % mod;
            }
        }
        copy(g, g + m + 1, f);
    }
    cout << f[m];
}
