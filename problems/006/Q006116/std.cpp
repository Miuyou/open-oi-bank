#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long n;
long long power(long long a, long long b)
{
    long long ans = 1;
    for (; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % mod;
        a = a * a % mod;
    }
    return ans;
}
long long get(long long p)
{
    long long k = 0;
    for (long long x = n; x; x /= p)
        k += x / p;
    return power(p % mod, k);
}
int main()
{
    long long x;
    cin >> n >> x;
    long long ans = 1;
    for (long long p = 2; p * p <= x; ++p)
        if (x % p == 0)
        {
            ans = ans * get(p) % mod;
            while (x % p == 0)
                x /= p;
        }
    if (x > 1)
        ans = ans * get(x) % mod;
    cout << ans;
}
