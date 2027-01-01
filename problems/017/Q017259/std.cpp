#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1LL << 60;
struct edge
{
    int x, y, w[2];
} e[10010];
int a[N];
long long f[2][N][2];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> e[i].x >> e[i].y >> e[i].w[0] >> e[i].w[1];
    for (int i = 1; i <= n; ++i)
        f[1][i][0] = f[1][i][1] = inf;
    f[1][1][a[1]] = 0;
    for (int i = 2; i <= k; ++i)
    {
        int t = i & 1;
        for (int j = 1; j <= n; ++j)
            f[t][j][0] = f[t][j][1] = inf;
        for (int j = 1; j <= m; ++j)
        {
            int x = e[j].x, y = e[j].y;
            for (int c = 0; c < 2; ++c)
            {
                int z = c ^ a[y];
                f[t][y][z] = min(f[t][y][z], f[t ^ 1][x][c] + e[j].w[c]);
            }
        }
    }
    long long ans = f[k & 1][n][0];
    cout << (ans == inf ? -1 : ans);
}
