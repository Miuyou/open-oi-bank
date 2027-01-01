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
    long long n, k;
    cin >> n >> k;
    long long s = n * n, t = n % 2;
    long long ans = power(k, s);
    ans += 2 * power(k, (s + 3 * t) / 4);
    ans += power(k, (s + t) / 2);
    ans += 2 * power(k, (s + n * t) / 2);
    ans += 2 * power(k, (s + n) / 2);
    cout << ans % mod * power(8, mod - 2) % mod;
}
