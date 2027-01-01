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
long long phi(long long n)
{
    long long z = n;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            z = z / i * (i - 1);
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        z = z / n * (n - 1);
    return z;
}
long long ord(long long a, long long m)
{
    if (m == 1)
        return 1;
    long long n = phi(m), z = n;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            while (n % i == 0)
                n /= i;
            while (z % i == 0 && power(a, z / i, m) == 1)
                z /= i;
        }
    if (n > 1 && power(a, z / n, m) == 1)
        z /= n;
    return z;
}
int main()
{
    int n, a;
    cin >> n >> a;
    long long d = ord(a, n);
    if (d % 2 == 0 && power(a, d / 2, n) == n - 1)
        cout << d / 2 << ' ' << n - 1;
    else
        cout << d << " 1";
}
