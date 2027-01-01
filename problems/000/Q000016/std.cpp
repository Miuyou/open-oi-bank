#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const int MOD = 1000000007;
char s[N];
long long f[N][N][2];

int main()
{
    int n;
    cin >> n >> (s + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int p = 0; p < 2; ++p)
            f[i][i][p] = (s[i] == '?' || s[i] == '0' + p);
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1, r = len; r <= n; ++l, ++r)
        {
            for (int p = 0; p < 2; ++p)
            {
                for (int k = l; k < r; ++k)
                {
                    f[l][r][p] = (f[l][r][p] + f[l][k][1 - p] * f[k + 1][r][1 - p]) % MOD;
                }
            }
        }
    }
    cout << f[1][n][0] << '\n';
}
