#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long s = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            s = s * a % mod;
    return s;
}
const int N = 200010;
long long fac[N], inv[N];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return fac[n] * inv[m] % mod * inv[n - m] % mod;
}
int a[N], b[N];
int main()
{
    int m, n = 0;
    cin >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i] >> b[i], n += a[i];
    init(n);
    int s = 0;
    long long ans = 1;
    for (int i = 1; i <= m; ++i)
    {
        ans = ans * C(s + 1, b[i]) % mod * C(a[i] - 1, b[i] - 1) % mod;
        s += a[i];
    }
    cout << ans;
}
