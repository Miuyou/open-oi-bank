#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2005][1005];
char s[2005];
int main()
{
    int n, k;
    cin >> n >> k >> (s + 1);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= k; ++j)
        {
            f[i][j] = f[i - 1][j];
            if (i >= 2 && s[i - 1] == '0')
            {
                f[i][j] = (f[i][j] + f[i - 2][j]) % mod;
                if (j)
                    f[i][j] = (f[i][j] + f[i - 2][j - 1]) % mod;
            }
        }
    }
    cout << f[n][k];
}
