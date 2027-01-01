#include <bits/stdc++.h>
using namespace std;
const int N = 225;
const int mod = 1000000007;
int f[N][N][2];
char a[N], s[N];
int main()
{
    int n;
    cin >> n >> (a + 1);
    if (n > 1)
        cin >> (s + 1);
    for (int i = 1; i <= n; ++i)
        f[i][i][a[i] - '0'] = 1;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int k = l; k < r; ++k)
            {
                for (int x = 0; x <= 1; ++x)
                {
                    for (int y = 0; y <= 1; ++y)
                    {
                        long long v = 1LL * f[l][k][x] * f[k + 1][r][y];
                        int *p = f[l][r];
                        if (s[k] == 'A' || s[k] == '?')
                            p[x & y] = (p[x & y] + v) % mod;
                        if (s[k] == 'O' || s[k] == '?')
                            p[x | y] = (p[x | y] + v) % mod;
                        if (s[k] == 'X' || s[k] == '?')
                            p[x ^ y] = (p[x ^ y] + v) % mod;
                    }
                }
            }
        }
    }
    cout << f[1][n][0] << " " << f[1][n][1];
}
