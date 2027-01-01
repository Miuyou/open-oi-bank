#include <bits/stdc++.h>
using namespace std;
const int N = 360;
long long d[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            if (i != j)
                d[i][j] = 1LL << 60;
    while (m--)
    {
        int x, y;
        long long l, r;
        cin >> x >> y >> l >> r;
        d[x][y] = min(d[x][y], r);
        d[y][x] = min(d[y][x], -l);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cout << -d[y][x] << " " << d[x][y] << "\n";
    }
}
