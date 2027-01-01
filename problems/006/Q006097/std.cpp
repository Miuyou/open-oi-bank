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
long long phi(long long x)
{
    long long z = x;
    for (long long i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            z = z / i * (i - 1);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        z = z / x * (x - 1);
    return z;
}
int main()
{
    long long a, m;
    string s;
    cin >> a >> m >> s;
    long long k = a == 1 ? m : (a - 1) * m, p = a == 1 ? m : phi(k);
    long long x = 0, t = 0;
    for (char c : s)
    {
        x = (x * 10 + c - '0') % p;
        t = min(p, t * 10 + c - '0');
    }
    if (a == 1)
        cout << x;
    else
    {
        if (t == p)
            x += p;
        long long v = (power(a, x, k) + k - 1) % k;
        cout << v / (a - 1);
    }
}
