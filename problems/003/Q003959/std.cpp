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
    long long g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
long long down(long long a, long long b)
{
    return a / b - (a % b < 0);
}
long long l, r, len;
void check(long long c, long long d)
{
    if (!d)
    {
        if (c < 0 || c > len)
            l = 1, r = 0;
        return;
    }
    if (d < 0)
        c = len - c, d = -d;
    l = max(l, -down(c, d));
    r = min(r, down(len - c, d));
}
long long solve()
{
    long long x, y, u, v, s;
    scanf("%lld%lld%lld%lld%lld", &x, &y, &u, &v, &s);
    long long a = y - v, b = u - x, p, h, g = exgcd(abs(a), abs(b), p, h);
    if (s % g)
        return 0;
    if (a < 0)
        p = -p;
    if (b < 0)
        h = -h;
    l = -2000000000000000000LL;
    r = -l;
    check(x + p * (s / g), b / g);
    check(y + h * (s / g), -a / g);
    return max(0LL, r - l + 1);
}
int main()
{
    int q;
    cin >> len >> q;
    while (q--)
        printf("%lld\n", solve());
}
