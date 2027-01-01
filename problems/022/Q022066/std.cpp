#include <bits/stdc++.h>
using namespace std;
const int N = 32;
int f[N][N][N][N], seen[N * N], cnt[N * N];
char a[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int timer = 0;
    long long ans = 0;
    for (int h = 1; h <= n; ++h)
    {
        for (int l = 1; l + h - 1 <= n; ++l)
        {
            int r = l + h - 1;
            for (int u = 1; u <= m; ++u)
            {
                for (int v = u; v <= m; ++v)
                {
                    ++timer;
                    for (int i = l; i <= r; ++i)
                    {
                        for (int j = u; j <= v; ++j)
                        {
                            if (a[i][j] == '.')
                                continue;
                            int t;
                            if (a[i][j] == 'A')
                            {
                                t = f[l][i - 1][u][j - 1] ^ f[i + 1][r][j + 1][v];
                            }
                            else
                            {
                                t = f[l][i - 1][j + 1][v] ^ f[i + 1][r][u][j - 1];
                            }
                            if (t <= n * m)
                                seen[t] = timer;
                        }
                    }
                    int z = 0;
                    while (seen[z] == timer)
                        ++z;
                    f[l][r][u][v] = z;
                    ans += cnt[z];
                    ++cnt[z];
                }
            }
        }
    }
    cout << ans;
}
