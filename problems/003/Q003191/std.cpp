#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll d;
ll count_part(ll k, ll l, ll r)
{
    if (l > r)
        return 0;
    ll ans = k / (2 * d) * (r - l + 1);
    return ans + max(0LL, min(k % (2 * d), r + 1) - l);
}
ll calc(ll k, ll a, ll b)
{
    return count_part(k, a, b) + count_part(k, max(2 * d - b, d + 1), min(2 * d - a, 2 * d - 1));
}
int main()
{
    int q;
    cin >> d >> q;
    while (q--)
    {
        ll l, r, a, b;
        scanf("%lld%lld%lld%lld", &l, &r, &a, &b);
        printf("%lld\n", calc(r + 1, a, b) - calc(l, a, b));
    }
}
