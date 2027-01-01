#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007, inv = (mod + 1) / 2;
long long c[5][5], f[5] = {1}, g[5], p[5];
int main()
{
    int n;
    cin >> n;
    for (int j = 0; j <= 4; ++j)
    {
        c[j][0] = 1;
        for (int k = 1; k <= j; ++k)
            c[j][k] = c[j - 1][k - 1] + c[j - 1][k];
    }
    while (n--)
    {
        long long a;
        cin >> a;
        a = 2 * (a + mod) % mod;
        p[0] = 1;
        for (int j = 1; j <= 4; ++j)
            p[j] = p[j - 1] * a % mod;
        for (int j = 0; j <= 4; ++j)
        {
            long long v = f[j];
            for (int k = 0; k <= j; ++k)
            {
                long long t = c[j][k] * p[j - k] % mod * f[k] % mod;
                if (k & 1)
                    v = (v - t + mod) % mod;
                else
                    v = (v + t) % mod;
            }
            g[j] = v * inv % mod;
        }
        copy(g, g + 5, f);
    }
    cout << (f[4] - f[2] * f[2] % mod + mod) % mod;
}
