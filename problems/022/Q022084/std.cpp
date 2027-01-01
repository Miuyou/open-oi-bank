#include <bits/stdc++.h>
using namespace std;
int p[6], q[6];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        p[i] = i;
    long long ans = 0;
    int cnt = 0;
    do
    {
        for (int j = 1; j <= m; ++j)
            q[j] = j;
        do
        {
            bool vis[6][6] = {};
            long long f[26] = {};
            f[0] = 1;
            for (int i = 1; i <= n; ++i)
            {
                for (int j = 1; j <= m; ++j)
                {
                    if (vis[i][j])
                        continue;
                    int x = i, y = j, d = 0;
                    while (!vis[x][y])
                    {
                        vis[x][y] = true;
                        ++d;
                        x = p[x];
                        y = q[y];
                    }
                    for (int t = k; t >= d; --t)
                        f[t] += f[t - d];
                }
            }
            ans += f[k];
            ++cnt;
        } while (next_permutation(q + 1, q + m + 1));
    } while (next_permutation(p + 1, p + n + 1));
    cout << ans / cnt;
}
