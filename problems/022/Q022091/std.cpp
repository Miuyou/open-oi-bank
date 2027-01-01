#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int c[N][N];
long long fac[N];
int choose(int n, int k)
{
    if (k < 0 || k > n)
        return 0;
    return c[n][k];
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    fac[0] = 1;
    c[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fac[i] = fac[i - 1] * i % mod;
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    long long ways = fac[m] * fac[n - m] % mod;
    for (int t = 1; t <= n; ++t)
    {
        long long ans = 0;
        for (int s = 1; s <= 2; ++s)
        {
            for (int x = k - s - t + 1; x <= k - t; ++x)
            {
                int y = m - x - (s == 2);
                ans = (ans + 1LL * choose(t - 1, x) * choose(n - t, y)) % mod;
            }
        }
        cout << ans * ways % mod << " ";
    }
}
