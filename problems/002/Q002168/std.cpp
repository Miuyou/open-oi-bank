#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll n, d, t;
ll count_seats(ll l, ll r)
{
    ll ans = 0;
    if (180 * (n - d) >= t * n)
        ans += max(0LL, min(r, d - 1) - max(l, 1LL) + 1);
    if (180 * d >= t * n)
        ans += max(0LL, r - max(l, d + 1) + 1);
    return ans;
}
int main()
{
    ll a, b, l, r;
    cin >> n >> a >> b >> l >> r >> t;
    d = (b - a + n) % n;
    l = (l - a + n) % n;
    r = (r - a + n) % n;
    if (l <= r)
        cout << count_seats(l, r) << "\n";
    else
        cout << count_seats(l, n - 1) + count_seats(0, r) << "\n";
}
