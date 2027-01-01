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
    long long n, a, b, l, r, x, y;
    cin >> n >> a >> b >> l >> r;
    long long d = exgcd(b, n, x, y);
    if (a % d)
    {
        cout << "-1 0";
        return 0;
    }
    n /= d;
    long long t = (-a / d * x % n + n) % n;
    if (t < l)
        t += (l - t + n - 1) / n * n;
    if (t > r)
        cout << "-1 0";
    else
        cout << t << " " << (r - t) / n + 1;
}
