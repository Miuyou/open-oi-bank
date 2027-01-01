#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
const int N = 500010, p = 998244353;
long long f[N], g[N];
int c[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    f[0] = 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[(x % m + m) % m];
        f[i] = f[i - 1] * i % p;
    }
    g[n] = power(f[n], p - 2, p);
    for (int i = n; i; --i)
        g[i - 1] = g[i] * i % p;
    long long ans = 0;
    for (int i = 0; i < m; ++i)
        if (c[i] >= k)
            ans = (ans + f[c[i]] * g[k] % p * g[c[i] - k]) % p;
    cout << ans;
}
