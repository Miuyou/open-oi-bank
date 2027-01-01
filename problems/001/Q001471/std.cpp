#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll who(ll n, ll r)
{
    if (n == 1)
        return 1;
    if (r <= n / 2)
        return 2 * r;
    ll j = who(n - n / 2, r - n / 2);
    if (n % 2 == 0)
        return 2 * j - 1;
    return j == 1 ? n : 2 * j - 3;
}
ll when(ll n, ll x)
{
    if (n == 1)
        return 1;
    if (x % 2 == 0)
        return x / 2;
    ll j = (x + 1) / 2;
    if (n % 2)
        j = x == n ? 1 : j + 1;
    return n / 2 + when(n - n / 2, j);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        char c;
        ll n, x;
        scanf(" %c%lld%lld", &c, &n, &x);
        printf("%lld\n", c == 'K' ? who(n, x) : when(n, x));
    }
}
