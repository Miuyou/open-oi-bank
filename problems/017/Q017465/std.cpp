#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 710;
long long f[N][N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int x = 1; x <= n; ++x)
    {
        for (int y = 1; y <= m; ++y)
        {
            if (x * y <= k)
                continue;
            int d = n * m - (n - x) * (m - y);
            long long s = n * m + x * (m - y) * f[x - 1][y] + (n - x) * y * f[x][y - 1];
            s += x * y * f[x - 1][y - 1];
            f[x][y] = s % mod * power(d, mod - 2) % mod;
        }
    }
    cout << f[n][m];
}
