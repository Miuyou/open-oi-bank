#include <bits/stdc++.h>
using namespace std;
const int N = 105;
const long long inf = 1LL << 60;
int c[N][N];
long long f[2][N][N];
void update(int u, int x, int y, int z, long long v)
{
    if (x == z || y == z)
        return;
    if (x > y)
        swap(x, y);
    f[u][x][y] = min(f[u][x][y], v);
}
int main()
{
    int n, m, d, p = 3, u = 0;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            cin >> c[i][j];
            f[0][i][j] = inf;
        }
    }
    f[0][1][2] = 0;
    for (int i = 1; i <= m; ++i)
    {
        int z;
        cin >> z;
        for (int x = 1; x <= n; ++x)
            fill(f[u ^ 1][x] + 1, f[u ^ 1][x] + n + 1, inf);
        for (int x = 1; x <= n; ++x)
        {
            for (int y = x + 1; y <= n; ++y)
            {
                long long v = f[u][x][y];
                if (v == inf)
                    continue;
                update(u ^ 1, x, y, z, v + c[p][z] + (i > 1 ? d : 0));
                update(u ^ 1, p, y, z, v + c[x][z]);
                update(u ^ 1, p, x, z, v + c[y][z]);
            }
        }
        u ^= 1;
        p = z;
    }
    long long ans = inf;
    for (int x = 1; x <= n; ++x)
    {
        for (int y = x + 1; y <= n; ++y)
            ans = min(ans, f[u][x][y]);
    }
    cout << ans;
}
