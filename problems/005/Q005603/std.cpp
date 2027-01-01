#include <bits/stdc++.h>
using namespace std;
const int N = 410;
const long long inf = 1LL << 60;
int n, m;
long long a[N][N], d[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (i != j)
                a[i][j] = d[i][j] = inf;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        a[x][y] = a[y][x] = d[x][y] = d[y][x] = w;
    }
    long long ans = inf;
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i < k; ++i)
            for (int j = 1; j < i; ++j)
                ans = min(ans, d[i][j] + a[i][k] + a[j][k]);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    }
    cout << (ans == inf ? -1 : ans);
}
