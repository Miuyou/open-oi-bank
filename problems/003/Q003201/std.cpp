#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll n, m;
ll mul(ll x, ll y)
{
    return min<__int128>((__int128)x * y, m);
}
ll power(ll x, ll k)
{
    ll ans = 1;
    while (k)
    {
        if (k & 1)
            ans = mul(ans, x);
        x = mul(x, x);
        k >>= 1;
    }
    return ans;
}
bool check(ll s)
{
    ll a = s / n, b = s % n;
    return mul(power(a, n - b), power(a + 1, b)) >= m;
}
int main()
{
    cin >> n >> m;
    ll l = n, r = n + m - 1;
    while (l < r)
    {
        ll s = (l + r) / 2;
        if (check(s))
            r = s;
        else
            l = s + 1;
    }
    cout << l << "\n";
}
