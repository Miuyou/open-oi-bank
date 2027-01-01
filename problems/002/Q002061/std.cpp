#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll pw[20];
ll power(ll a, ll k, ll m)
{
    ll ans = 1;
    a %= m;
    while (k)
    {
        if (k & 1)
            ans = (__int128)ans * a % m;
        a = (__int128)a * a % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    pw[0] = 1;
    for (int i = 1; i <= 18; ++i)
        pw[i] = pw[i - 1] * 10;
    int q;
    scanf("%d", &q);
    while (q--)
    {
        ll a, k;
        int r, d;
        scanf("%lld%lld%d%d", &a, &k, &r, &d);
        ll x = power(a, k, pw[r + d]);
        printf("%0*lld\n", d, x / pw[r]);
    }
}
