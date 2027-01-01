#include <bits/stdc++.h>
using namespace std;
const int N = 105, mod = 1000000007;
int m;
struct mat
{
    int a[N][N];
} b;
long long f[N], g[N];
mat operator*(const mat &x, const mat &y)
{
    mat z = {};
    for (int i = 1; i <= m; ++i)
    {
        for (int k = 1; k <= m; ++k)
            if (x.a[i][k])
            {
                for (int j = 1; j <= m; ++j)
                {
                    z.a[i][j] = (z.a[i][j] + 1LL * x.a[i][k] * y.a[k][j]) % mod;
                }
            }
    }
    return z;
}
int main()
{
    int n, t;
    long long k;
    cin >> n >> t >> k;
    m = 2 * n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        b.a[n + i][i] = 1;
    }
    while (t--)
    {
        int x, y, d, c;
        cin >> x >> y >> d >> c;
        if (d == 2)
            x += n;
        b.a[y][x] = (b.a[y][x] + c) % mod;
    }
    for (; k; k >>= 1)
    {
        if (k & 1)
        {
            for (int i = 1; i <= m; ++i)
            {
                g[i] = 0;
                for (int j = 1; j <= m; ++j)
                    g[i] = (g[i] + b.a[i][j] * f[j]) % mod;
            }
            copy(g + 1, g + m + 1, f + 1);
        }
        b = b * b;
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << " ";
}
