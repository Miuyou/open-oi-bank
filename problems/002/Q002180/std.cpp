#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
ld part(ll a, ll b, ll d)
{
    ll x = a * a + d * d - b * b, y = 2 * a * d;
    ld t = atan2l(sqrtl((ld)(y - x) * (y + x)), x);
    return a * a * (t - sinl(2 * t) / 2);
}
int main()
{
    ll a, b, d;
    cin >> a >> b >> d;
    ld ans = 0;
    if (d <= abs(a - b))
        ans = acosl(-1.L) * min(a, b) * min(a, b);
    else if (d < a + b)
        ans = part(a, b, d) + part(b, a, d);
    printf("%.12Lf\n", ans);
}
