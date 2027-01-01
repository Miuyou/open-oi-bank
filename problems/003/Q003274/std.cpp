#include <bits/stdc++.h>
using namespace std;
const int N = 125;
const long long inf = 1LL << 60;
int a[N][N];
long long f[2][N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 0; i <= n; ++i)
        fill(f[0][i], f[0][i] + n + 1, -inf);
    f[0][1][1] = a[1][1];
    for (int s = 1; s <= n + m - 2; ++s)
    {
        int p = s & 1, q = p ^ 1;
        for (int i = 0; i <= n; ++i)
            fill(f[p][i], f[p][i] + n + 1, -inf);
        int l = max(1, s + 2 - m), r = min(n, s + 1);
        for (int x = l; x <= r; ++x)
        {
            for (int y = l; y <= r; ++y)
            {
                long long &v = f[p][x][y];
                for (int i = x - 1; i <= x; ++i)
                    for (int j = y - 1; j <= y; ++j)
                        v = max(v, f[q][i][j]);
                v += a[x][s + 2 - x];
                if (x != y)
                    v += a[y][s + 2 - y];
            }
        }
    }
    cout << f[(n + m - 2) & 1][n][n];
}
