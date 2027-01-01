#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    ll g = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return g;
}
ll inv(ll a, ll m)
{
    ll x, y;
    a = (a % m + m) % m;
    if (exgcd(a, m, x, y) != 1)
        return -1;
    return (x % m + m) % m;
}
const int N = 1000005;
int a[N], f[N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        f[i] = 1LL * f[i - 1] * a[i] % m;
    }
    ll x = inv(f[n], m);
    if (x >= 0)
    {
        for (int i = 1; i <= n; ++i)
            printf("%lld%c", x * a[i] % m, i == n ? '\n' : ' ');
        return 0;
    }
    int l = 1, r = n;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (gcd(f[mid], m) == 1)
            l = mid + 1;
        else
            r = mid;
    }
    ll p = f[l - 1];
    for (int i = l + 1; i <= n; ++i)
        p = p * a[i] % m;
    x = inv(p, m);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", i == l ? x : -1, i == n ? '\n' : ' ');
}
