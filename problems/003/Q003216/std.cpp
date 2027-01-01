#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll sq(ll x)
{
    return x * x;
}
int main()
{
    ll a[3];
    int q;
    cin >> a[0] >> a[1] >> a[2] >> q;
    while (q--)
    {
        ll x[3], r, l = 0, h = 0;
        scanf("%lld%lld%lld%lld", &x[0], &x[1], &x[2], &r);
        for (int i = 0; i < 3; ++i)
        {
            l += sq(x[i] - clamp(x[i], 0LL, a[i]));
            h += max(sq(x[i]), sq(x[i] - a[i]));
        }
        puts(l <= r * r && r * r <= h ? "YES" : "NO");
    }
}
