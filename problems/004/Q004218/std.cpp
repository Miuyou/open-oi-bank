#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
long long f[7][7];
int main()
{
    int m, k;
    cin >> m >> k;
    if (k > m)
    {
        cout << 0;
        return 0;
    }
    f[0][0] = 1;
    for (int i = 1; i <= 6; ++i)
        for (int j = 1; j <= i; ++j)
            f[i][j] = f[i - 1][j - 1] + j * f[i - 1][j];
    long long ans = f[6][k] + 3 * f[4][k] + 12 * f[3][k] + 8 * f[2][k];
    for (int i = 0; i < k; ++i)
        ans = ans * (m - i) % mod;
    cout << ans * power(24, mod - 2) % mod;
}
