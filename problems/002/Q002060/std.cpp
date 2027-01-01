#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll mul(ll x, ll y, ll b)
{
    if (!x || !y)
        return 0;
    if (x > b / y)
        return b + 1;
    return x * y;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, k, b;
        scanf("%lld%lld%lld", &a, &k, &b);
        ll ans = 1;
        a = min(a, b + 1);
        while (k)
        {
            if (k & 1)
                ans = mul(ans, a, b);
            a = mul(a, a, b);
            k >>= 1;
        }
        printf("%lld\n", ans > b ? -1 : ans);
    }
}
