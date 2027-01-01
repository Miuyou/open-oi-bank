#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll a, d, p, q, l, r;
    cin >> a >> d >> p >> q >> l >> r;
    if (!a && !d)
    {
        cout << l << " " << r << "\n";
        return 0;
    }
    auto delta = [&](ll i)
    {
        return p * d - (q - p) * (a + (__int128)d * i);
    };
    ll t = r;
    while (l < t)
    {
        ll m = (l + t) / 2;
        if (delta(m) <= 0)
            t = m;
        else
            l = m + 1;
    }
    cout << l << " " << l + (l < r && delta(l) == 0) << "\n";
}
