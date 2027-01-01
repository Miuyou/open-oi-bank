#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
using ll = long long;
int n, w[200010];
ll k;
ll num(ll t, int i)
{
    return (t / w[i] + 1) / 2;
}
bool enough(ll t)
{
    ll sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        sum += num(t, i);
        if (sum >= k)
            return true;
    }
    return false;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    if (!k)
    {
        cout << "0 1\n";
        return 0;
    }
    ll l = 1, r = (2 * k - 1) * w[1];
    while (l < r)
    {
        ll m = (l + r) / 2;
        if (enough(m))
            r = m;
        else
            l = m + 1;
    }
    ll ans = 0;
    int c = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll x = num(l - 1, i);
        c += num(l, i) - x;
        k -= x;
        ans = (ans + x * x % mod * w[i]) % mod;
    }
    init(c);
    ans = (ans + k * (l % mod)) % mod;
    cout << ans << " " << C(c, k) << "\n";
}
