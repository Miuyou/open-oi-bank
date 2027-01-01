#include <bits/stdc++.h>
using namespace std;
const int N = 2010, mod = 1000000007;
int a[N][2], f[N][N], g[N][N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i][0] >> a[i][1];
    long long inv = (mod + 1) / 2;
    for (int len = 1; len < n; ++len)
    {
        for (int i = 1; i + len <= n; ++i)
        {
            int j = i + len;
            long long x = 0, y = 0;
            for (int k = 0; k < 2; ++k)
            {
                int u = i + a[i][k], v = j - a[j][k];
                if (u < j)
                    x += g[u][j];
                y += v <= i ? 1 : f[i][v];
            }
            f[i][j] = x * inv % mod;
            g[i][j] = y * inv % mod;
        }
    }
    cout << f[1][n];
}
