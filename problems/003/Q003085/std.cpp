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
long long a[20];
int main()
{
    int n;
    long long s;
    cin >> n >> s;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    long long f = 1, ans = 0;
    for (int i = 1; i < n; ++i)
        f = f * i % mod;
    for (int mask = 0; mask < (1 << n); ++mask)
    {
        long long t = s;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1)
                t -= a[i] + 1;
        if (t < 0)
            continue;
        long long v = 1;
        for (int j = 1; j < n; ++j)
            v = v * ((t + j) % mod) % mod;
        if (__builtin_popcount(mask) & 1)
            ans -= v;
        else
            ans += v;
    }
    cout << (ans % mod + mod) % mod * power(f, mod - 2) % mod;
}
