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
bool check(int a, int p, int m)
{
    if (a % p == 0)
        return false;
    int n = m - m / p, x = n;
    for (int i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            if (power(a, n / i, m) == 1)
                return false;
            while (x % i == 0)
                x /= i;
        }
    return x == 1 || power(a, n / x, m) != 1;
}
int main()
{
    int p, e, a;
    cin >> p >> e >> a;
    int m = 1;
    while (e--)
        m *= p;
    puts(check(a, p, m) ? "Yes" : "No");
}
