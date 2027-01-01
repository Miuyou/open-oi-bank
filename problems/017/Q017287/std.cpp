#include <bits/stdc++.h>
using namespace std;
const int N = 2000010, M = 2010, mod = 1000000007;
struct point
{
    int x, y;
    bool operator<(const point &p) const
    {
        return x == p.x ? y < p.y : x < p.x;
    }
} a[M];
long long fac[N], inv[N], f[M], g[M];
long long C(point a, point b)
{
    int x = b.x - a.x, y = b.y - a.y;
    if (x < 0 || y < 0)
        return 0;
    return fac[x + y] * inv[x] % mod * inv[y] % mod;
}
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
        cin >> a[i].x >> a[i].y;
    sort(a + 1, a + k + 1);
    fac[0] = 1;
    for (int i = 1; i <= n + m; ++i)
        fac[i] = fac[i - 1] * i % mod;
    long long b = fac[n + m], t = 1;
    for (int e = mod - 2; e; e >>= 1)
    {
        if (e & 1)
            t = t * b % mod;
        b = b * b % mod;
    }
    inv[n + m] = t;
    for (int i = n + m; i; --i)
        inv[i - 1] = inv[i] * i % mod;
    for (int i = 1; i <= k; ++i)
    {
        f[i] = C({1, 1}, a[i]);
        for (int j = 1; j < i; ++j)
            f[i] = (f[i] - f[j] * C(a[j], a[i]) % mod + mod) % mod;
    }
    long long ans = 0;
    for (int i = k; i >= 1; --i)
    {
        g[i] = C(a[i], {n, m});
        for (int j = i + 1; j <= k; ++j)
            g[i] = (g[i] - C(a[i], a[j]) * g[j] % mod + mod) % mod;
        ans = (ans + f[i] * g[i]) % mod;
    }
    cout << ans;
}
