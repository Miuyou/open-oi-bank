#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int f[N][N], g[N][N], l[N], r[N];
char a[N];
int main()
{
    int n, q;
    cin >> n >> q >> (a + 1);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= n; ++j)
        {
            if (j && a[i] != ')')
                f[i][j] = f[i - 1][j - 1];
            if (a[i] != '(')
                f[i][j] = (f[i][j] + f[i - 1][j + 1]) % mod;
        }
    }
    g[n][0] = 1;
    for (int i = n - 1; i >= 0; --i)
    {
        for (int j = 0; j <= n; ++j)
        {
            if (a[i + 1] != ')')
                g[i][j] = g[i + 1][j + 1];
            if (j && a[i + 1] != '(')
                g[i][j] = (g[i][j] + g[i + 1][j - 1]) % mod;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= n; ++j)
        {
            if (j < n)
                l[i] = (l[i] + 1LL * f[i - 1][j] * g[i][j + 1]) % mod;
            if (j)
                r[i] = (r[i] + 1LL * f[i - 1][j] * g[i][j - 1]) % mod;
        }
    }
    while (q--)
    {
        int i;
        char c;
        cin >> i >> c;
        int ans = 0;
        if (c != ')')
            ans += l[i];
        if (c != '(')
            ans += r[i];
        cout << ans % mod << "\n";
    }
}
