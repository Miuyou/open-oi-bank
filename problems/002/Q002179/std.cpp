#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
ll a, b, h;
bool check(ll w)
{
    ll x = a * a - w * w, y = b * b - w * w;
    ll t = x * y - h * h * (x + y);
    if (t < 0)
        return false;
    return (i128)t * t >= (i128)4 * h * h * h * h * x * y;
}
int main()
{
    cin >> a >> b >> h;
    ll l = 0, r = min(a, b) - 1;
    while (l < r)
    {
        ll m = (l + r + 1) / 2;
        if (check(m))
            l = m;
        else
            r = m - 1;
    }
    cout << l << "\n";
}
