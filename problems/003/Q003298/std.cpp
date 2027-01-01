#include <bits/stdc++.h>
using namespace std;
const int N = 245;
const long long inf = 1LL << 60;
long long w[N], c[N], d[N], x[N], g[N][N], f[21][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i] >> c[i] >> d[i];
        w[i + n] = w[i];
        c[i + n] = c[i];
        d[i + n] = d[i];
    }
    for (int j = 2; j <= 2 * n; ++j)
    {
        x[j] = x[j - 1] + d[j - 1];
        g[j - 1][j] = c[j];
        for (int i = j - 2; i >= 1; --i)
            g[i][j] = g[i + 1][j] + w[i + 1] * (x[j] - x[i + 1]);
    }
    long long ans = inf;
    for (int s = 1; s <= n; ++s)
    {
        memset(f, 0x3f, sizeof f);
        f[0][s] = 0;
        for (int t = 1; t <= k; ++t)
        {
            for (int j = s + 1; j <= s + n; ++j)
            {
                for (int i = s; i < j; ++i)
                    f[t][j] = min(f[t][j], f[t - 1][i] + g[i][j]);
            }
        }
        ans = min(ans, f[k][s + n]);
    }
    cout << ans;
}
