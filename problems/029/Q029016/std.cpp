#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll m;
ll rem(ll x)
{
    x %= m;
    return x < 0 ? x + m : x;
}
ll power(ll x, ll k)
{
    ll ans = 1 % m;
    x = rem(x);
    for (; k; k >>= 1, x = x * x % m)
        if (k & 1)
            ans = ans * x % m;
    return ans;
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        ll s, a, b, k, n;
        cin >> s >> a >> b >> k >> n >> m;
        if (a == 1)
        {
            cout << (b ? "NONE " : "ALL ") << rem(s + n % m * b) << '\n';
            continue;
        }
        ll c = b / (1 - a), u = rem(s - c);
        ll y = u * power(a, k) % m;
        ll x = rem(u * power(a, n) + c);
        cout << "ONE " << c << ' ' << y << ' ' << x << '\n';
    }
}
