#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
int main()
{
    int n;
    long long l, r, a = 0, m = 1;
    cin >> n >> l >> r;
    while (n--)
    {
        long long b, p, x, y;
        cin >> p >> b;
        long long d = exgcd(m % p, p, x, y);
        if ((b - a) % d)
        {
            cout << "0 -1";
            return 0;
        }
        p /= d;
        long long k = (((b - a) / d % p) * x % p + p) % p;
        a += m * k;
        m *= p;
    }
    if (a > r)
    {
        cout << "0 -1";
        return 0;
    }
    long long t = a + (r - a) / m * m;
    if (t < l)
        cout << "0 -1";
    else
        cout << (t - l) / m + 1 << " " << t;
}
