#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
long long x[N];
int c[N], f[N], g[N], s[N];
int main()
{
    int n, k;
    long long l, r;
    cin >> n >> k >> l >> r;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        f[i] = 1;
    }
    for (int t = 2; t <= k; ++t)
    {
        fill(s + 1, s + n + 1, 0);
        int p = 1, q = 1, tot = 0;
        for (int i = 1; i <= n; ++i)
        {
            while (q < i && x[i] - x[q] >= l)
            {
                tot = (tot + f[q]) % mod;
                s[c[q]] = (s[c[q]] + f[q]) % mod;
                q++;
            }
            while (p < q && x[i] - x[p] > r)
            {
                tot = (tot - f[p] + mod) % mod;
                s[c[p]] = (s[c[p]] - f[p] + mod) % mod;
                p++;
            }
            g[i] = (tot - s[c[i]] + mod) % mod;
        }
        copy(g + 1, g + n + 1, f + 1);
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans;
}
