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
int p[2010];
bool vis[2010];
long long f[2010], w[2010];
int main()
{
    int n, g, c, k;
    cin >> n >> g >> c >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = k; j >= 1; --j)
            f[j] = j * (f[j] + f[j - 1]) % mod;
        f[0] = 0;
        w[i] = f[k];
    }
    long long ans = 0;
    for (int i = 1; i <= g; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &p[j]);
        fill(vis + 1, vis + n + 1, false);
        int d = 0;
        for (int j = 1; j <= n; ++j)
            if (!vis[j])
            {
                ++d;
                for (int x = j; !vis[x]; x = p[x])
                    vis[x] = true;
            }
        ans = (ans + w[d]) % mod;
    }
    long long den = g;
    for (int i = 1; i <= k; ++i)
    {
        ans = ans * (c - i + 1) % mod;
        den = den * i % mod;
    }
    cout << ans * power(den, mod - 2) % mod << "\n";
}
