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
int n, k;
long long ways(int a, int w)
{
    int b = (n * n - a) / w;
    long long ans = 0;
    for (int i = 0; i <= min(k, a); ++i)
        if ((k - i) % w == 0)
            ans = (ans + C(a, i) * C(b, (k - i) / w)) % mod;
    return ans;
}
int main()
{
    cin >> n >> k;
    init(n * n);
    long long ans = C(n * n, k);
    ans += 2 * ways(n % 2, 4);
    ans += ways(n % 2, 2);
    ans += 2 * ways(n % 2 * n, 2);
    ans += 2 * ways(n, 2);
    cout << ans % mod * power(8, mod - 2) % mod;
}
