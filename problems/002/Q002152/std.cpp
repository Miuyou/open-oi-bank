#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll b, c, d, l, r, u, v;
int check(ll x)
{
    ll y = d / x;
    return l <= x - c && x - c <= r && u <= y - b && y - b <= v;
}
int main()
{
    cin >> b >> c >> d >> l >> r >> u >> v;
    d += b * c;
    ll ans = 0;
    if (!d)
    {
        bool x = l <= -c && -c <= r, y = u <= -b && -b <= v;
        if (x)
            ans += v - u + 1;
        if (y)
            ans += r - l + 1;
        if (x && y)
            --ans;
    }
    else
    {
        for (ll i = 1; i * i <= abs(d); ++i)
            if (d % i == 0)
            {
                ans += check(i) + check(-i);
                ll j = abs(d) / i;
                if (i != j)
                    ans += check(j) + check(-j);
            }
    }
    cout << ans << "\n";
}
