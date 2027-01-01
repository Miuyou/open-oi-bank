#include <bits/stdc++.h>
using namespace std;
struct Root
{
    long long a, b;
};
Root simplify(long long n)
{
    long long a = 1, b = 1;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        while (n % (p * p) == 0)
        {
            a *= p;
            n /= p * p;
        }
        if (n % p == 0)
        {
            b *= p;
            n /= p;
        }
    }
    return {a, b * n};
}
int main()
{
    int x, y;
    cin >> x >> y;
    Root u = simplify(x), v = simplify(y);
    long long g = gcd(u.b, v.b);
    long long a = u.a * g, b = u.b / g * (v.b / g), c = v.a * v.b;
    long long d = gcd(a, c);
    cout << a / d << ' ' << b << ' ' << c / d;
}
