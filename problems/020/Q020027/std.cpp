#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll T, l, d, r, u, x, y, a, b;
bool limit(ll p, ll v, ll low, ll high, ll &L, ll &R)
{
    if (low > high)
        return false;
    if (!v)
        return low <= p && p <= high;
    if (v < 0)
    {
        v = -v;
        p = -p;
        swap(low, high);
        low = -low;
        high = -high;
    }
    if (p > high)
        return false;
    if (p < low)
        L = max(L, (low - p + v - 1) / v);
    R = min(R, (high - p) / v);
    return L <= R;
}
ll countin(ll k)
{
    ll L = 0, R = T;
    if (!limit(x, a, l + k, r - k, L, R))
        return 0;
    if (!limit(y, b, d + k, u - k, L, R))
        return 0;
    return R - L + 1;
}
int main()
{
    cin >> T >> l >> d >> r >> u >> x >> y >> a >> b;
    ll c = countin(0), i = countin(1);
    cout << i << " " << c - i << " " << T + 1 - c;
}
