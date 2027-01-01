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
    ll n, a, b, m;
    string w;
    cin >> n >> a >> b >> m >> w;
    ll s = 0, t = 1;
    for (char c : w)
    {
        s = s * 10 + c - '0';
        t *= 10;
    }
    ll x, d;
    if (n < s || !solve(a * t, b - a * s, m, x, d))
    {
        cout << "0\n";
        return 0;
    }
    if (!x && w[0] == '0')
        x += d;
    ll r = (n - s) / t;
    cout << (x > r ? 0 : (r - x) / d + 1) << '\n';
}
