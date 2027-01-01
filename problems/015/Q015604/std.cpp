#include <bits/stdc++.h>
using namespace std;
const int N = 460;
const long long inf = 1LL << 60;
int a[N];
long long d[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        fill(d[i] + 1, d[i] + n + 1, inf);
        d[i][i] = 0;
    }
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        d[u][v] = w;
    }
    for (int k = 2; k <= n; ++k)
    {
        for (int i = 2; i <= n; ++i)
        {
            for (int j = 2; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    long long best = inf;
    int cnt = 0;
    for (int x = 2; x <= n; ++x)
    {
        for (int y = 2; y <= n; ++y)
        {
            if (a[x] >= a[y] || d[1][x] == inf || d[x][y] == inf || d[y][1] == inf)
                continue;
            long long t = d[1][x] + d[x][y] + d[y][1];
            if (t < best)
            {
                best = t;
                cnt = 1;
            }
            else if (t == best)
                ++cnt;
        }
    }
    if (best == inf)
        cout << "-1 0";
    else
        cout << best << " " << cnt;
}
