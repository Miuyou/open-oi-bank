#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sumdigit(ll x)
{
    ll s = 0;
    for (ll p = 1; p <= x; p *= 10)
    {
        ll h = x / (10 * p), d = x / p % 10, r = x % p;
        s += 45 * h * p + d * (d - 1) / 2 * p + d * (r + 1);
    }
    return s;
}
int main()
{
    ll n;
    int q;
    cin >> n >> q;
    ll low[10], high[10], base[10], len[10];
    int d = 0;
    for (ll p = 1; p <= n; p *= 10)
    {
        ++d;
        low[d] = p;
        high[d] = min(n, 10 * p - 1);
        base[d] = sumdigit(p - 1);
        len[d] = d * (sumdigit(high[d]) - base[d]);
    }
    for (int i = 1; i <= q; ++i)
    {
        ll k;
        cin >> k;
        int j = 1;
        while (k > len[j])
            k -= len[j++];
        ll l = low[j], r = high[j];
        while (l < r)
        {
            ll m = (l + r) / 2;
            if (j * (sumdigit(m) - base[j]) >= k)
                r = m;
            else
                l = m + 1;
        }
        k -= j * (sumdigit(l - 1) - base[j]);
        cout << to_string(l)[(k - 1) % j] << (i == q ? '\n' : ' ');
    }
}
