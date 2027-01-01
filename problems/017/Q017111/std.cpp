#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 1000000007;
int s[N], f[2][N];
char a[N], p[N];
int main()
{
    int n, m;
    cin >> n >> m >> (a + 1) >> (p + 1);
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        s[i] = (s[i - 1] + w) % mod;
    }
    f[0][0] = 1;
    for (int t = 1; t <= m; ++t)
    {
        int u = t % 2;
        long long x = 0, y = 0;
        f[u][0] = 0;
        for (int i = 1; i <= n; ++i)
        {
            int v = f[1 - u][i - 1];
            x = (x + v) % mod;
            y = (y + 1LL * v * s[i - 1]) % mod;
            f[u][i] = a[i] == p[t] ? ((1 + s[i - 1]) * x - y + mod) % mod : 0;
        }
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + 1LL * f[m % 2][i] * (1 + s[n] - s[i] + mod)) % mod;
    cout << ans;
}
