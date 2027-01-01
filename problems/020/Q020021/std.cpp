#include <bits/stdc++.h>
using namespace std;
using ll = long long;
set<ll> bad;
int main()
{
    int n;
    ll l, r, mn = 1000000000000LL, mx = -1000000000000LL;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        ll x;
        cin >> x;
        mn = min(mn, x);
        mx = max(mx, x);
        bad.insert(x + 1);
    }
    for (int b : {1, 2, 4})
    {
        ll p = 1LL << (8 * b);
        ll a = max(l, mx - p + 2), c = min(r, mn);
        ll ans = max(0LL, c - a + 1);
        a = max(l, mx - p / 2 + 1);
        c = min(r, mn + p / 2);
        if (a <= c)
        {
            ans += c - a + 1;
            for (ll x : bad)
                if (a <= x && x <= c)
                    --ans;
        }
        if (ans)
        {
            cout << b << " " << ans;
            return 0;
        }
    }
    cout << "-1 0";
}
