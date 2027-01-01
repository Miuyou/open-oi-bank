#include <bits/stdc++.h>
using namespace std;
const int N = 360, mod = 1000000007;
int g[N][N], c[N][N], b[N];
long long s[N], f[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
        g[i][i] = 1;
    }
    for (int i = 1; i < n; ++i)
        cin >> b[i];
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            f[l][r] = 1LL << 60;
            for (int k = l; k < r; ++k)
            {
                long long v = (s[r] - s[l - 1]) * b[k] + f[l][k] + f[k + 1][r];
                int w = 1LL * c[r - l - 1][k - l] * g[l][k] % mod * g[k + 1][r] % mod;
                if (v < f[l][r])
                {
                    f[l][r] = v;
                    g[l][r] = w;
                }
                else if (v == f[l][r])
                    g[l][r] = (g[l][r] + w) % mod;
            }
        }
    }
    cout << f[1][n] << " " << g[1][n];
}
