#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128;
ll d, a, b;
i128 t;
i128 sum(ll k)
{
    return (i128)k * (2 * a + (k - 1) * b) / 2;
}
ll cut(ll l, ll r, bool up, bool strict)
{
    ++r;
    while (l < r)
    {
        ll m = (l + r) / 2;
        i128 z = sum(m) - t;
        if (!up)
            z = -z;
        if (z >= strict)
            r = m;
        else
            l = m + 1;
    }
    return l;
}
ll count_eq(ll l, ll r, bool up)
{
    return cut(l, r, up, 1) - cut(l, r, up, 0);
}
int main()
{
    int n;
    ll target, ans = 0;
    cin >> n >> target;
    t = target;
    while (n--)
    {
        scanf("%lld%lld%lld", &d, &a, &b);
        if (!b)
            ans += count_eq(1, d, a >= 0);
        else
        {
            ll l = 0, r = d;
            while (l < r)
            {
                ll m = (l + r + 1) / 2, z = a + (m - 1) * b;
                if (b > 0 ? z <= 0 : z >= 0)
                    l = m;
                else
                    r = m - 1;
            }
            ans += count_eq(1, l, b < 0) + count_eq(l + 1, d, b > 0);
        }
        t -= sum(d);
    }
    cout << ans << "\n";
}
