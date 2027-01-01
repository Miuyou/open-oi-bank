#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
const long long inf = 1LL << 60;
int w[N][2];
long long f[2][N][2];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int b, c;
        cin >> w[i][0] >> b >> c;
        w[i][1] = min(b, c);
    }
    long long ans = inf;
    for (int s = 0; s <= 1 && s <= k; ++s)
    {
        for (int j = 0; j <= k; ++j)
            f[1][j][0] = f[1][j][1] = inf;
        f[1][s][s] = 0;
        for (int i = 1; i < n; ++i)
        {
            int p = i % 2;
            for (int j = 0; j <= k; ++j)
                f[1 - p][j][0] = f[1 - p][j][1] = inf;
            for (int j = 0; j <= k; ++j)
                for (int t = 0; t <= 1; ++t)
                    for (int u = 0; u <= 1 && j + u <= k; ++u)
                        f[1 - p][j + u][u] = min(f[1 - p][j + u][u], f[p][j][t] + w[i][t != u]);
        }
        for (int t = 0; t <= 1; ++t)
            ans = min(ans, f[n % 2][k][t] + w[n][s != t]);
    }
    cout << ans;
}
