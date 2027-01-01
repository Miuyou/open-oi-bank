#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int count_p(ll x, ll p)
{
    int e = 0;
    while (x % p == 0)
    {
        x /= p;
        ++e;
    }
    return e;
}

void solve()
{
    ll a, b, p, l, r;
    cin >> a >> b >> p >> l >> r;
    if (a % p == 0 || b % p == 0)
    {
        cout << 0 << ' ' << l << ' ' << r - l + 1 << '\n';
        return;
    }
    ll h = 1;
    int k = 0;
    if (p == 2)
    {
        h = 2;
        k = count_p(a - b, p) + count_p(a + b, p);
    }
    else if ((a - b) % p == 0)
        k = count_p(a - b, p);
    else
    {
        h = 2;
        k = count_p(a + b, p);
    }
    ll u = (l - 1) / h, v = r / h;
    if (u == v)
    {
        int ans = p == 2 ? count_p(a - b, p) : 0;
        cout << ans << ' ' << l << " 1\n";
        return;
    }
    while (v / p > u / p)
    {
        u /= p;
        v /= p;
        h *= p;
        ++k;
    }
    cout << k << ' ' << (u + 1) * h << ' ' << v - u << '\n';
}

int main()
{
    int T;
    cin >> T;
    while (T--)
        solve();
}
