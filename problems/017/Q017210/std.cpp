#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 1000000007;
int n, p[N], a[N], b[N], g[N], s[N];
void work(int x, int k, int f[])
{
    f[x] = 1;
    while (k--)
    {
        fill(g + 1, g + n + 1, 0);
        for (int i = 2; i <= n; ++i)
        {
            int y = p[i];
            g[y] = (g[y] + f[i]) % mod;
            g[i] = (g[i] + f[y]) % mod;
        }
        copy(g + 1, g + n + 1, f + 1);
    }
}
int main()
{
    int x, y, k, t;
    cin >> n >> x >> y >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    work(x, k, a);
    work(y, t, b);
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        s[i] = (s[i] + b[i]) % mod;
        ans = (ans + 1LL * a[i] * (s[i] - b[i] + mod)) % mod;
        if (i > 1)
            s[p[i]] = (s[p[i]] + s[i]) % mod;
    }
    cout << ans;
}
