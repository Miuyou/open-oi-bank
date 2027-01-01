#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 62;
long long w[N][2];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long m, a, b;
        cin >> m >> a >> b;
        for (int t = 0; t <= 1; ++t)
        {
            if (m < t)
            {
                w[i][t] = -inf;
                continue;
            }
            long long x = b > 0 ? m - (m - t) % 2 : t;
            w[i][t] = t * a + x * b;
        }
    }
    long long ans = -inf;
    for (int u = 0; u <= 1; ++u)
        for (int v = 0; v <= 1; ++v)
        {
            if (w[1][u] == -inf || w[2][v] == -inf)
                continue;
            long long f[2][2] = {{-inf, -inf}, {-inf, -inf}};
            f[u][v] = w[1][u] + w[2][v];
            for (int i = 3; i <= n; ++i)
            {
                long long g[2][2] = {{-inf, -inf}, {-inf, -inf}};
                for (int p = 0; p < 2; ++p)
                    for (int q = 0; q < 2; ++q)
                    {
                        if (f[p][q] == -inf)
                            continue;
                        for (int t = 0; t < 2; ++t)
                            if (p + q + t && w[i][t] != -inf)
                                g[q][t] = max(g[q][t], f[p][q] + w[i][t]);
                    }
                for (int p = 0; p < 2; ++p)
                    for (int q = 0; q < 2; ++q)
                        f[p][q] = g[p][q];
            }
            for (int p = 0; p < 2; ++p)
                for (int q = 0; q < 2; ++q)
                    if (p + q + u && q + u + v)
                        ans = max(ans, f[p][q]);
        }
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
