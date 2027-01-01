#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
ll a[200010], b[200010];
ll gap(ll d)
{
    ll l = a[0], r = b[0];
    for (int i = 1; i < n; ++i)
    {
        l = max(l, a[i] - i * d);
        r = min(r, b[i] - i * d);
    }
    return l - r;
}
int main()
{
    ll d;
    cin >> n >> d;
    for (int i = 0; i < n; ++i)
        scanf("%lld%lld", &a[i], &b[i]);
    ll l = -d, r = d;
    while (l < r)
    {
        ll m = l + (r - l) / 2;
        if (gap(m) <= gap(m + 1))
            r = m;
        else
            l = m + 1;
    }
    if (gap(l) > 0)
    {
        cout << "0\n";
        return 0;
    }
    l = -d;
    while (l < r)
    {
        ll m = l + (r - l) / 2;
        if (gap(m) <= 0)
            r = m;
        else
            l = m + 1;
    }
    r = d;
    ll x = l;
    while (x < r)
    {
        ll m = x + (r - x + 1) / 2;
        if (gap(m) <= 0)
            x = m;
        else
            r = m - 1;
    }
    cout << r - l + 1 << " " << l << " " << r << "\n";
}
