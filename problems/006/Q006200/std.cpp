#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = (__int128)ans * a % m;
        a = (__int128)a * a % m;
    }
    return ans;
}
long long solve(long long x, long long p, int k)
{
    long long c = 1;
    while (k >= 2 && x % p == 0 && x / p % p == 0)
    {
        x /= p;
        x /= p;
        k -= 2;
        c *= p;
    }
    if (!k)
        return c;
    if (x % p == 0)
        return k == 1 ? c : 0;
    if (p == 2)
    {
        if (k == 1)
            return c;
        if (k == 2)
            return x % 4 == 1 ? c * 2 : 0;
        return x % 8 == 1 ? c * 4 : 0;
    }
    return power(x, (p - 1) / 2, p) == 1 ? 2 * c : 0;
}
int main()
{
    long long a, m, ans = 1;
    cin >> a >> m;
    for (long long p = 2; p * p <= m; ++p)
        if (m % p == 0)
        {
            int k = 0;
            while (m % p == 0)
            {
                ++k;
                m /= p;
            }
            ans *= solve(a, p, k);
        }
    if (m > 1)
        ans *= solve(a, m, 1);
    cout << ans;
}
