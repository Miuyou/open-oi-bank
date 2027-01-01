#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2005][2005];
char s[2005];
int main()
{
    int n;
    cin >> n >> s;
    int m = 0, k = 0;
    for (int i = 0; i < n; ++i)
    {
        if (s[i] != 'S')
            ++m;
        if (s[i] == 'P')
            ++k;
    }
    f[0][0] = f[1][0] = 1;
    for (int i = 2; i <= m; ++i)
    {
        f[i][0] = (f[i - 1][0] + 1LL * (i - 1) * f[i - 2][0]) % mod;
        for (int j = 1; j <= i; ++j)
        {
            long long t = 1LL * (i - j) * f[i - 2][j - 1];
            if (j > 1)
                t += 1LL * (j - 1) * f[i - 2][j - 2];
            f[i][j] = t % mod;
        }
    }
    cout << f[m][k];
}
