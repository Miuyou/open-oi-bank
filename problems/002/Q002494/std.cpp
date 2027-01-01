#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long c(long long x)
{
    long long a = x, b = x - 1;
    if (a % 2 == 0)
        a /= 2;
    else
        b /= 2;
    return a % mod * (b % mod) % mod;
}
int main()
{
    long long n;
    cin >> n;
    long long all = c(n + 1), ans = all;
    for (long long t = 1; t < n; t *= 2)
    {
        for (int j = 0; j < 2; ++j)
        {
            long long x = n / t + j, num = j ? n % t : t - n % t;
            long long cnt = (all - c(n + 2 - x) + mod) % mod;
            ans = (ans + 2 * cnt * (num % mod)) % mod;
        }
    }
    cout << ans;
}
