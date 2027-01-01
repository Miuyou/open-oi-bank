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
int main()
{
    long long n, m, h, w;
    int k;
    cin >> n >> m >> h >> w >> k;
    long long fac = 1, ans = 0;
    for (int i = 1; i <= k; ++i)
        fac = fac * i % mod;
    for (int s = 0; s < 16; ++s)
    {
        long long x = h - ((s & 1) != 0) - ((s & 2) != 0);
        long long y = w - ((s & 4) != 0) - ((s & 8) != 0);
        if (h == 1 && (s & 3))
            x = 0;
        if (w == 1 && (s & 12))
            y = 0;
        if (x * y < k)
            continue;
        long long t = 1;
        for (int i = 0; i < k; ++i)
            t = t * ((x * y - i) % mod) % mod;
        ans += __builtin_parity(s) ? -t : t;
    }
    ans = (ans % mod + mod) * power(fac, mod - 2) % mod;
    cout << ans * (n - h + 1) % mod * (m - w + 1) % mod << "\n";
}
