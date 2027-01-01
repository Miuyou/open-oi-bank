#include <bits/stdc++.h>
using namespace std;

const int N = 135, mod = 998244353;
int a[N], b[N], c[N][N], f[N][N][N];

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    for (int i = 0; i <= n; i++)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; j++)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int l = n; l >= 1; l--)
    {
        for (int u = 1; u <= n; u++)
            f[l][l][u] = (a[l] == b[u]);
        for (int r = l + 1; r <= n; r++)
        {
            for (int u = 1; u + r - l <= n; u++)
            {
                for (int k = l; k < r; k++)
                {
                    int x = k - l + 1, y = r - k;
                    long long t = 1LL * f[l][k][u] * f[k + 1][r][u + x];
                    t += 1LL * f[l][k][u + y] * f[k + 1][r][u];
                    f[l][r][u] = (f[l][r][u] + t % mod * c[r - l - 1][k - l]) % mod;
                }
            }
        }
    }
    cout << f[1][n][1] << "\n";
    return 0;
}
