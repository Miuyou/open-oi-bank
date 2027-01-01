#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int c[305][305], f[305][305];
char s[305];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
    }
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k && j <= i; ++j)
        {
            for (int t = 1; t <= i; ++t)
            {
                if (s[t] == '1')
                    f[i][j] = (f[i][j] + 1LL * c[i - 1][t - 1] * f[i - t][j - 1]) % mod;
            }
        }
    }
    cout << f[n][k];
}
