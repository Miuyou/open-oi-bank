#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll n, m, k;
ll countLE(ll x)
{
    ll cnt = 0;
    for (ll l = 1, h; l <= m; l = h + 1)
    {
        ll v = n / l;
        if (!v)
        {
            if (x == n)
                cnt += m - l + 1;
            break;
        }
        h = min(m, n / v);
        ll p = max(l, (n - x + v - 1) / v);
        if (p <= h)
            cnt += h - p + 1;
    }
    return cnt;
}
int main()
{
    cin >> n >> m >> k;
    ll l = 0, r = n;
    while (l < r)
    {
        ll mid = (l + r) / 2;
        if (countLE(mid) >= k)
            r = mid;
        else
            l = mid + 1;
    }
    cout << l << '\n';
}
