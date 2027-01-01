#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll a, b, c;
__int128 value(ll x)
{
    return ((__int128)a * x + b) * x + c;
}
int main()
{
    ll L, R;
    cin >> a >> b >> c >> L >> R;
    bool rev = a < 0;
    if (rev)
        a = -a, b = -b, c = 1 - c;
    ll l = L, r = R;
    while (l < r)
    {
        ll m = l + (r - l) / 2;
        if (value(m + 1) >= value(m))
            r = m;
        else
            l = m + 1;
    }
    ll p = l;
    vector<pair<ll, ll>> ans;
    if (value(p) > 0)
    {
        if (rev)
            ans.push_back({L, R});
    }
    else
    {
        l = L;
        r = p;
        while (l < r)
        {
            ll m = l + (r - l) / 2;
            if (value(m) <= 0)
                r = m;
            else
                l = m + 1;
        }
        ll x = l;
        l = p;
        r = R;
        while (l < r)
        {
            ll m = l + (r - l + 1) / 2;
            if (value(m) <= 0)
                l = m;
            else
                r = m - 1;
        }
        if (!rev)
            ans.push_back({x, l});
        else
        {
            if (L < x)
                ans.push_back({L, x - 1});
            if (l < R)
                ans.push_back({l + 1, R});
        }
    }
    cout << ans.size() << "\n";
    for (auto [x, y] : ans)
        cout << x << " " << y << "\n";
}
