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
    ll m, t;
    int k;
    string a, b;
    cin >> m >> t >> k >> a >> b;
    ll r = 0, h = 1, lim = 1;
    for (char c : a)
        r = (r * 10 + c - '0') % m;
    for (int i = 1; i <= k; ++i)
        r = r * 10 % m, lim *= 10;
    for (char c : b)
    {
        h = h * 10 % m;
        r = (r * 10 + c - '0') % m;
    }
    ll x, d;
    if (!solve(h, t - r, m, x, d) || x >= lim)
        cout << "0 -1\n";
    else
        cout << (lim - 1 - x) / d + 1 << ' ' << setfill('0') << setw(k) << x << '\n';
}
