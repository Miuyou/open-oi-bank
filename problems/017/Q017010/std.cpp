#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int a[3][N], u[8], v[8];
long long f[8][8], g[8][8];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < 3; ++i)
        for (int j = 1; j <= n; ++j)
            cin >> a[i][j];
    for (int x = 0; x < 8; ++x)
    {
        u[x] = __builtin_popcount(x & 3);
        v[x] = __builtin_popcount(x & 6);
        fill(f[x], f[x] + 8, -inf);
    }
    f[0][0] = 0;
    for (int j = 1; j <= n; ++j)
    {
        long long w[8] = {};
        for (int z = 0; z < 8; ++z)
        {
            fill(g[z], g[z] + 8, -inf);
            for (int i = 0; i < 3; ++i)
                if (z >> i & 1)
                    w[z] += a[i][j];
        }
        for (int x = 0; x < 8; ++x)
            for (int y = 0; y < 8; ++y)
                if (f[x][y] != -inf)
                    for (int z = 0; z < 8; ++z)
                    {
                        int p = u[x] + u[y] + u[z], q = v[x] + v[y] + v[z];
                        if (j >= 3 && (p < 2 || p > 3 || q < 2 || q > 3))
                            continue;
                        g[y][z] = max(g[y][z], f[x][y] + w[z]);
                    }
        memcpy(f, g, sizeof f);
    }
    long long ans = -inf;
    for (auto &row : f)
        for (long long x : row)
            ans = max(ans, x);
    cout << ans;
}
