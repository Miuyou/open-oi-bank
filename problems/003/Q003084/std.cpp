#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 1000000007;
long long f[N][2], p[N];
int main()
{
    int n;
    cin >> n;
    p[0] = 1;
    for (int i = 1; i <= n; ++i)
        p[i] = p[i - 1] * i % mod;
    f[0][0] = 1;
    for (int i = 1; i < n; ++i)
        for (int j = i; j >= 1; --j)
        {
            f[j][0] = (f[j][0] + f[j][1]) % mod;
            f[j][1] = (2 * f[j - 1][0] + f[j - 1][1]) % mod;
        }
    long long ans = 0;
    for (int j = 0; j < n; ++j)
    {
        long long t = (f[j][0] + f[j][1]) * p[n - j] % mod;
        if (j & 1)
            ans -= t;
        else
            ans += t;
    }
    cout << (ans % mod + mod) % mod;
}
