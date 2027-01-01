#include <bits/stdc++.h>
using namespace std;
const int N = 405;
const int mod = 1000000007;
int f[N][N], c[N][N];
char s[N];
int main()
{
    cin >> (s + 1);
    int n = strlen(s + 1);
    c[0][0] = 1;
    for (int i = 1; i <= n / 2; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    for (int i = 1; i <= n + 1; ++i)
        f[i][i - 1] = 1;
    for (int len = 2; len <= n; len += 2)
    {
        int h = len / 2;
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            for (int k = l + 1; k <= r; k += 2)
            {
                if (s[l] != s[k])
                    continue;
                int m = (k - l + 1) / 2;
                long long v = 1LL * f[l + 1][k - 1] * f[k + 1][r] % mod;
                f[l][r] = (f[l][r] + v * c[h][m]) % mod;
            }
        }
    }
    cout << f[1][n];
}
