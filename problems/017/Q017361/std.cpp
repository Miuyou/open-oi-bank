#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int a[13], b[13];
long long f[13][13], g[13][13];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int j = 1; j <= k; ++j)
        cin >> b[j];
    for (int i = 1; i <= m; ++i)
        fill(f[i] + 1, f[i] + k + 1, inf);
    f[1][1] = 0;
    while (n--)
    {
        int x;
        cin >> x;
        for (int i = 1; i <= m; ++i)
            fill(g[i] + 1, g[i] + k + 1, inf);
        for (int i = 1; i <= m; ++i)
        {
            for (int j = 1; j <= k; ++j)
                if (f[i][j] < inf)
                {
                    int u = i % m + 1, v = j % k + 1;
                    g[u][j] = min(g[u][j], f[i][j] + abs(x - a[i]));
                    g[i][v] = min(g[i][v], f[i][j] + abs(x - b[j]));
                }
        }
        for (int i = 1; i <= m; ++i)
            copy(g[i] + 1, g[i] + k + 1, f[i] + 1);
    }
    long long ans = inf;
    for (int i = 1; i <= m; ++i)
    {
        for (int j = 1; j <= k; ++j)
            ans = min(ans, f[i][j]);
    }
    cout << ans;
}
