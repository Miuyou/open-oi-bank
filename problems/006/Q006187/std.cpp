#include <bits/stdc++.h>
using namespace std;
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
int main()
{
    long long p, k, d;
    cin >> p >> k >> d;
    long long t = gcd(p - 1, k);
    cout << (((p - 1) / t) % d == 0 ? phi(d) * t : 0);
}
