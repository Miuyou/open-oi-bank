#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sq(ll x)
{
    return x * x;
}
int ways(ll d, ll t)
{
    if (d > sq(t))
        return 2;
    return d == sq(t);
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        ll x, y, r, a, b, s;
        scanf("%lld%lld%lld%lld%lld%lld", &x, &y, &r, &a, &b, &s);
        ll d = sq(x - a) + sq(y - b);
        if (!d)
            puts(r == s ? "INF" : "0");
        else
            printf("%d\n", ways(d, r - s) + ways(d, r + s));
    }
}
