#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
long long f[4010], b[4010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    sort(b + 1, b + n + 1);
    for (int h = 0; h <= k; ++h)
        f[h] = h;
    for (int r = k + 1; r <= n; ++r)
    {
        int all = r * (r - 1) / 2;
        long long inv = power(all, mod - 2);
        for (int h = r; h >= 1; --h)
        {
            int x = h * (h - 1) / 2;
            f[h] = (x * f[h - 1] + (all - x) * f[h]) % mod * inv % mod;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + (b[i] - b[i - 1]) * f[n - i + 1]) % mod;
    cout << ans;
}
