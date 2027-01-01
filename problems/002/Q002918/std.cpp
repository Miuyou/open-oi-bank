#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, b, c, x, y;
        scanf("%lld%lld%lld", &a, &b, &c);
        if (!b)
        {
            if (!c)
                puts("0 0");
            else if (a && c % a == 0)
                printf("%lld 0\n", c / a);
            else
                puts("None");
            continue;
        }
        ll g = exgcd(abs(a), abs(b), x, y), m = abs(b) / g;
        if (c % g)
        {
            puts("None");
            continue;
        }
        if (a < 0)
            x = -x;
        x = (x * (c / g) % m + m) % m;
        if (x >= m - x)
            x -= m;
        y = (c - a * x) / b;
        printf("%lld %lld\n", x, y);
    }
}
