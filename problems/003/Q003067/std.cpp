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
    long long n;
    cin >> n;
    long long ans = 0;
    if (n >= 1)
        ans = n % mod * power(2, n - 1) % mod;
    if (n >= 2)
        ans = (ans + n % mod * ((n - 1) % mod) % mod * power(2, n - 2)) % mod;
    cout << ans;
}
