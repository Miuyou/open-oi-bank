#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long power(long long a, int b)
{
    long long t = 1;
    for (; b; b >>= 1, a = a * a % mod)
        if (b & 1)
            t = t * a % mod;
    return t;
}

const int N = 500010;
long long f[N], g[N];
void init(int n)
{
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * i % mod;
    g[n] = power(f[n], mod - 2);
    for (int i = n; i; --i)
        g[i - 1] = g[i] * i % mod;
}
long long C(int n, int m)
{
    if (m < 0 || m > n)
        return 0;
    return f[n] * g[m] % mod * g[n - m] % mod;
}

int main()
{
    int n, k;
    long long a;
    cin >> n >> k >> a;
    init(n);
    long long ans = a % mod, s = 0;
    for (int i = 2, x; i <= n; ++i)
    {
        cin >> x;
        ans = ans * x % mod;
        s = (s + x) % mod;
    }
    ans = ans * C(n - 2, k - 1) % mod;
    ans = ans * power(a, k - 1) % mod * power(s, n - 1 - k) % mod;
    cout << ans;
}
