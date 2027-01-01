#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll countvisits(ll s, ll z, ll m, ll c)
{
    ll f = (z - s + m) % m;
    if (!f)
        f = m;
    if (f > c)
        return 0;
    return (c - f) / m + 1;
}
int main()
{
    int n;
    ll W, p, y, ans = 0;
    cin >> n >> W >> p >> y;
    bool right = true;
    for (int i = 1; i <= n; ++i)
    {
        ll d, c;
        cin >> d >> c;
        if (!c)
            continue;
        ll l = p - (p - 1) / d * d, h = (W - l) / d;
        if (!h)
        {
            if (p == y)
                ans += c;
            continue;
        }
        ll m = 2 * h, s = (p - l) / d;
        if (!right)
            s = (m - s) % m;
        if (y >= l && (y - l) % d == 0)
        {
            ll k = (y - l) / d;
            ans += countvisits(s, k, m, c);
            if (k > 0 && k < h)
                ans += countvisits(s, m - k, m, c);
        }
        s = (s + c) % m;
        p = l + min(s, m - s) * d;
        right = (s > 0 && s <= h);
    }
    cout << ans << " " << p << " " << (right ? 'R' : 'L');
}
