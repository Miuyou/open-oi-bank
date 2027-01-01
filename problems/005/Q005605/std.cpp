#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
int n, m, q;
long long d[N][N];
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (i != j)
                d[i][j] = inf;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        long long w;
        cin >> x >> y >> w;
        d[x][y] = d[y][x] = min(d[x][y], w);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    while (q--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        int cnt = 0;
        long long ans = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j < i; ++j)
            {
                long long t = min(d[i][x] + d[y][j], d[i][y] + d[x][j]) + w;
                d[i][j] = d[j][i] = min(d[i][j], t);
                if (d[i][j] != inf)
                {
                    cnt++;
                    ans += d[i][j];
                }
            }
        cout << cnt << " " << ans << "\n";
    }
}
