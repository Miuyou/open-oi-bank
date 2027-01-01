#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
int main()
{
    ll a, b, h, p, q;
    cin >> a >> b >> h >> p >> q;
    ll l = 0, r = h;
    while (l < r)
    {
        ll m = (l + r) / 2;
        if ((i128)m * q * (2 * a * h + (b - a) * m) >= (i128)p * h * h * (a + b))
            r = m;
        else
            l = m + 1;
    }
    cout << l << "\n";
}
