#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
i128 cube(ll t)
{
    if (t <= 0)
        return 0;
    return (i128)t * t * t;
}
int main()
{
    ll a, b, c;
    int q;
    cin >> a >> b >> c >> q;
    while (q--)
    {
        ll t;
        scanf("%lld", &t);
        i128 ans = cube(t) - cube(t - a) - cube(t - b) - cube(t - c);
        ans += cube(t - a - b) + cube(t - b - c) + cube(t - c - a) - cube(t - a - b - c);
        printf("%lld\n", (ll)ans);
    }
}
