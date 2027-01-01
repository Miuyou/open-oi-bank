#include <bits/stdc++.h>
using namespace std;
const int N = 210;
long long d[N][N], f[1 << 20];
int odd[N], a[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    memset(d, 0x3f, sizeof d);
    for (int i = 1; i <= n; ++i)
        d[i][i] = 0;
    long long ans = 0;
    odd[s] ^= 1;
    odd[t] ^= 1;
    while (m--)
    {
        int x, y;
        long long w;
        cin >> x >> y >> w;
        odd[x] ^= 1;
        odd[y] ^= 1;
        ans += w;
        d[x][y] = d[y][x] = min(d[x][y], w);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int k = 0;
    for (int i = 1; i <= n; ++i)
        if (odd[i])
            a[k++] = i;
    memset(f, 0x3f, sizeof f);
    f[0] = 0;
    for (int i = 1; i < (1 << k); ++i)
    {
        if (__builtin_parity(i))
            continue;
        int x = __builtin_ctz(i), rest = i ^ (1 << x);
        for (int j = rest; j; j -= j & -j)
        {
            int y = __builtin_ctz(j);
            f[i] = min(f[i], f[rest ^ (1 << y)] + d[a[x]][a[y]]);
        }
    }
    cout << ans + f[(1 << k) - 1];
}
