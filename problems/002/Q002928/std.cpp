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
const int N = 200005;
ll a[N], u[N], v[N], x[N];
int main()
{
    int n;
    ll t;
    scanf("%d%lld", &n, &t);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    ll g = a[1];
    for (int i = 2; i <= n; ++i)
        g = exgcd(g, a[i], u[i], v[i]);
    if (t % g)
    {
        puts("None");
        return 0;
    }
    ll m = a[1], k = t / g;
    for (int i = n; i >= 2; --i)
    {
        x[i] = (k * v[i] % m + m) % m;
        t -= x[i] * a[i];
        k = (k * u[i] % m + m) % m;
    }
    x[1] = t / m;
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", x[i], i == n ? '\n' : ' ');
}
