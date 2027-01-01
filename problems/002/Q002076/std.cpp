#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Cost
{
    ll mul, sq;
};
Cost calc(ll n)
{
    Cost a = {0, 0};
    for (ll p = 1; p <= n; p *= 2)
    {
        ll len = 2 * p;
        a.mul += (n + 1) / len * p + max(0LL, (n + 1) % len - p);
        if (p > 1)
            a.sq += n - p + 1;
    }
    return a;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll l, r;
        scanf("%lld%lld", &l, &r);
        Cost x = calc(l - 1), y = calc(r);
        printf("%lld %lld\n", y.mul - x.mul, y.sq - x.sq);
    }
}
