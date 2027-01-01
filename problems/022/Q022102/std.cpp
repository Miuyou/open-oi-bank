#include <bits/stdc++.h>
using namespace std;
const int M = 25, mod = 1000000007;
int n, m, f[2][M][M], g[2][M][M], a[M][M];
string c, d, t;
void work(int x, int y, char ch)
{
    for (int l = 0; l <= m; ++l)
    {
        for (int r = l; r <= m; ++r)
        {
            a[l][r] = f[x][l][r];
            if (r > l && t[r - 1] == ch)
                a[l][r] = (a[l][r] + f[x][l][r - 1]) % mod;
        }
    }
    for (int l = 0; l <= m; ++l)
    {
        for (int r = l; r <= m; ++r)
        {
            long long s = 0;
            for (int k = l; k <= r; ++k)
                s += 1LL * a[l][k] * f[y][k][r] % mod;
            g[x][l][r] = s % mod;
        }
    }
}
int main()
{
    cin >> n >> c >> d >> t;
    m = t.size();
    for (int i = 0; i <= m; ++i)
        f[0][i][i] = f[1][i][i] = 1;
    for (int i = 0; i < n; ++i)
    {
        int u = d[i] - '0';
        work(0, u, c[i]);
        work(1, u ^ 1, c[i] == 'A' ? 'B' : 'A');
        memcpy(f, g, sizeof f);
    }
    cout << f[0][0][m];
}
