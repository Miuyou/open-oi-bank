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
int order(int a, int m)
{
    int x = m, t = m;
    for (int i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            t -= t / i;
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        t -= t / x;
    x = t;
    for (int i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            while (x % i == 0)
                x /= i;
            while (t % i == 0 && power(a, t / i, m) == 1)
                t /= i;
        }
    if (x > 1 && power(a, t / x, m) == 1)
        t /= x;
    return t;
}
int main()
{
    long long a;
    int m, d, c = 0;
    cin >> a >> m >> d;
    m /= gcd(a, (long long)m);
    while (gcd(d, m) > 1)
    {
        m /= gcd(d, m);
        ++c;
    }
    cout << c << " " << (m == 1 ? 0 : order(d, m));
}
