#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
ll n, l, r, p, q, s;
i128 sum;
i128 calc(ll x)
{
    return (n + 1) * (sum + (i128)x * x) - (i128)(s + x) * (s + x);
}
bool check(ll x)
{
    return calc(x) * q <= (i128)(n + 1) * (n + 1) * p;
}
int main()
{
    cin >> n >> l >> r >> p >> q;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        scanf("%lld", &x);
        s += x;
        sum += (i128)x * x;
    }
    ll m = l;
    for (ll i = s / n - 1; i <= s / n + 1; ++i)
    {
        ll x = clamp(i, l, r);
        if (calc(x) < calc(m))
            m = x;
    }
    if (!check(m))
    {
        cout << "0\n";
        return 0;
    }
    ll t = m;
    while (l < t)
    {
        ll mid = l + (t - l) / 2;
        if (check(mid))
            t = mid;
        else
            l = mid + 1;
    }
    t = m;
    while (t < r)
    {
        ll mid = t + (r - t + 1) / 2;
        if (check(mid))
            t = mid;
        else
            r = mid - 1;
    }
    cout << r - l + 1 << "\n";
}
