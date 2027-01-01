#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[2005][1005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k && j <= i; ++j)
            f[i][j] = (f[i - 1][j - 1] + f[i - j][j]) % mod;
    }
    int m = n - k * (k - 1) / 2;
    cout << f[n][k] << " " << (m < 0 ? 0 : f[m][k]);
}
