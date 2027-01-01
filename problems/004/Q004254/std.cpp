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
long long x[4005], y[4005];
int main()
{
    int n;
    long long t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long a = y[i], b = 1;
        for (int j = 1; j <= n; ++j)
        {
            if (i == j)
                continue;
            a = a * (t - x[j] + mod) % mod;
            b = b * (x[i] - x[j] + mod) % mod;
        }
        ans = (ans + a * power(b, mod - 2)) % mod;
    }
    cout << ans;
}
