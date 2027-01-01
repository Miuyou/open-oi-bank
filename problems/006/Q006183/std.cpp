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
    long long cnt = 0, z = 1;
    for (int i = 1; i * i <= n; ++i)
        if (n % i == 0)
        {
            long long d = ord(a, i);
            cnt += phi(i) / d;
            z = max(z, d);
            if (n / i != i)
            {
                d = ord(a, n / i);
                cnt += phi(n / i) / d;
                z = max(z, d);
            }
        }
    cout << cnt << ' ' << z;
}
