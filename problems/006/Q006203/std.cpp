#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
int main()
{
    long long p, k, a, x;
    cin >> p >> k >> a >> x;
    long long m = p, y = power(2 * x, p - 2, p);
    for (int i = 1; i < k; ++i)
    {
        long long d = ((__int128)a - (__int128)x * x) / m % p;
        long long t = (d * y % p + p) % p;
        x += t * m;
        m *= p;
    }
    cout << x;
}
