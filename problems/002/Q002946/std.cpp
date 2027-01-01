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
bool solve(ll a, ll b, ll m, ll &x, ll &d)
{
    a = (a % m + m) % m;
    b = (b % m + m) % m;
    ll y, g = exgcd(a, m, x, y);
    if (b % g)
        return false;
    d = m / g;
    x = (x * (b / g) % d + d) % d;
    return true;
}
int main()
{
    ll n, s, d, m, a, b, x, h;
    cin >> n >> s >> d >> m >> a >> b;
    if (!solve(a * d, b - a * s, m, x, h) || x >= n)
    {
        cout << "-1 0\n";
        return 0;
    }
    ll cnt = (n - 1 - x) / h + 1;
    cout << x << ' ' << min(cnt, m / gcd(d * h, m)) << '\n';
}
