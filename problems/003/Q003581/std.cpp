#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int countpath(ll l, ll r, ll x, ll y)
{
    if (l == r)
        return 1;
    ll mid = (l + r) / 2;
    if (y <= mid)
        return 1 + countpath(l, mid, x, y);
    if (x > mid)
        return 1 + countpath(mid + 1, r, x, y);
    return 1 + countpath(l, mid, x, x) + countpath(mid + 1, r, y, y);
}
int main()
{
    ll n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        ll x, y;
        scanf("%lld%lld", &x, &y);
        if (x > y)
            swap(x, y);
        int k = countpath(1, n, x, y);
        printf("%d %lld\n", k, 2 * n - 1 - k);
    }
}
