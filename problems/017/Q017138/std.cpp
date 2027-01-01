#include <bits/stdc++.h>
using namespace std;
const int N = 310, M = 110;
const long long inf = 1LL << 60;
int d[N], a[N], b[N], c[N];
long long f[N][M][M];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    for (int i = 1; i <= n; ++i)
        cin >> d[i] >> a[i] >> b[i] >> c[i];
    for (int j = 0; j <= x; ++j)
        for (int k = 0; k <= y; ++k)
            if (j || k)
                f[n + 1][j][k] = inf;
    for (int i = n; i >= 1; --i)
        for (int j = 0; j <= x; ++j)
            for (int k = 0; k <= y; ++k)
            {
                int u = max(0, j - a[i]), v = max(0, k - b[i]);
                f[i][j][k] = min(f[i + 1][j][k], f[i + d[i]][u][v] + c[i]);
            }
    cout << (f[1][x][y] == inf ? -1 : f[1][x][y]);
}
