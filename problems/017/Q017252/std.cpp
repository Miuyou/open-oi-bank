#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int p[N];
long long f[N][51][2], g[51][2];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        f[i][0][0] = f[i][1][1] = 1;
    }
    for (int y = n; y > 1; --y)
    {
        int x = p[y];
        for (int i = 0; i <= k; ++i)
            g[i][0] = g[i][1] = 0;
        for (int i = 0; i <= k; ++i)
        {
            for (int j = 0; j + i <= k; ++j)
            {
                g[i + j][0] = (g[i + j][0] + f[x][i][0] * (f[y][j][0] + f[y][j][1])) % mod;
                g[i + j][1] = (g[i + j][1] + f[x][i][1] * f[y][j][0]) % mod;
            }
        }
        for (int i = 0; i <= k; ++i)
        {
            f[x][i][0] = g[i][0];
            f[x][i][1] = g[i][1];
        }
    }
    cout << (f[1][k][0] + f[1][k][1]) % mod;
}
