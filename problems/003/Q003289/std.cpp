#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[2][3010], g[2][3010];
int main()
{
    int n, k, a;
    cin >> n >> k >> a;
    for (int t = 0; t < 2; ++t)
    {
        fill(f[t], f[t] + k + 1, -inf);
        fill(g[t], g[t] + k + 1, -inf);
    }
    f[0][0] = 0;
    if (k >= 1)
        g[1][1] = a;
    for (int i = 2; i <= n; ++i)
    {
        cin >> a;
        for (int t = 0; t < 2; ++t)
        {
            for (int j = k; j >= 0; --j)
            {
                f[t][j] = max(f[t][j], g[t][j]);
                g[t][j] = -inf;
                if (j && !(i == n && t) && f[t][j - 1] != -inf)
                    g[t][j] = f[t][j - 1] + a;
            }
        }
    }
    long long ans = max({f[0][k], f[1][k], g[0][k], g[1][k]});
    if (ans == -inf)
        cout << "Impossible";
    else
        cout << ans;
}
