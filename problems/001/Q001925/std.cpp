#include <bits/stdc++.h>
using namespace std;
struct Root
{
    long long a, b;
};
Root simplify(long long n)
{
    if (!n)
        return {0, 1};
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
    long long n;
    cin >> n;
    Root x = simplify(n);
    cout << x.a << ' ' << x.b;
}
