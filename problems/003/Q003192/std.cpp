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
    if (n == 1)
    {
        cout << "1 1\n";
        return 0;
    }
    long long k = n / 3, ans = 1;
    int x = 1;
    if (n % 3 == 2)
    {
        x = 2;
        ans = (k + 1) % mod;
    }
    if (n % 3 == 1)
    {
        --k;
        x = 4;
        long long u = k + 1, v = k + 2;
        if (u % 2 == 0)
            u /= 2;
        else
            v /= 2;
        ans = ((k + 1) % mod + u % mod * (v % mod)) % mod;
    }
    cout << power(3, k) * x % mod << " " << ans << "\n";
}
