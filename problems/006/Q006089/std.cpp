#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
long long p, b;
long long sum(long long x, long long n)
{
    if (x % p == 1)
        return n % p;
    return (power(x, n, p) + p - 1) * power(x - 1, p - 2, p) % p;
}
int main()
{
    int a;
    cin >> a >> b >> p;
    long long ans = 1;
    for (int i = 2; i * i <= a; ++i)
        if (a % i == 0)
        {
            int k = 0;
            while (a % i == 0)
            {
                a /= i;
                ++k;
            }
            ans = ans * sum(i, b * k + 1) % p;
        }
    if (a > 1)
        ans = ans * sum(a, b + 1) % p;
    cout << ans;
}
