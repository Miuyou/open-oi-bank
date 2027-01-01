#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
ll a, d, p, q, w;
ll power(ll x, int k)
{
    ll ans = 1;
    for (; k; k >>= 1, x *= x)
        if (k & 1)
            ans *= x;
    return ans;
}
ll pre(int k)
{
    if (!k)
        return 0;
    if (p == q)
        return (a + (k - 1) * d) * w;
    ll g = q * (w - power(p, k) * power(q, n - k)) / (q - p);
    return a * w + d * (g - w);
}
void print(ll x, ll y)
{
    if (y < 0)
    {
        x = -x;
        y = -y;
    }
    ll t = gcd(x, y);
    printf("%lld/%lld", x / t, y / t);
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int l, r;
        cin >> n >> a >> d >> p >> q >> l >> r;
        w = power(q, n);
        ll last = a + (n - 1) * d;
        ll all = pre(n) - last * power(p, n);
        ll part = (r == n + 1 ? all : pre(r)) - pre(l - 1);
        print(part, w);
        putchar(' ');
        if (p == q)
            print((a + last) * n / 2, 1);
        else
            print(all * q, w * (q - p));
        putchar('\n');
    }
}
