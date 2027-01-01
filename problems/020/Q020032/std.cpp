#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll x, y, a, b, ans = 0;
    cin >> x >> y >> a >> b;
    while (x >= a || y >= b)
    {
        ll u = x / a, v = y / b;
        ll k = LLONG_MAX;
        if (u)
            k = x % a / u + 1;
        if (u < v)
            k = min(k, y % b / (v - u) + 1);
        if (u > v)
            k = min(k, (b - 1 - y % b) / (u - v) + 1);
        x -= k * u;
        y += k * (u - v);
        ans += k;
    }
    cout << ans << " " << x << " " << y;
}
