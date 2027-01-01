#include <bits/stdc++.h>
using namespace std;
const int N = 1805;
long long f[N][N];
int a[N][N], b[N][N];
int main()
{
    int n, m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, v;
        scanf("%d%d%d", &x, &y, &v);
        f[x][y] += v;
    }
    for (int i = n; i; --i)
    {
        a[i][i] = b[i][i] = i;
        for (int j = 1; j <= n; ++j)
            f[i][j] += f[i + 1][j] + f[i][j - 1] - f[i + 1][j - 1];
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            long long best = 1LL << 60;
            for (int k = a[l][r - 1]; k <= a[l + 1][r] && k < r; ++k)
            {
                long long v = f[l][k] + f[k + 1][r];
                if (v < best)
                    best = v, a[l][r] = k;
            }
            f[l][r] += best;
            for (int k = b[l][r - 1]; k <= b[l + 1][r] && k < r; ++k)
            {
                if (f[l][k] + f[k + 1][r] == best)
                    b[l][r] = k;
            }
        }
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        printf("%lld %d %d\n", f[l][r], a[l][r], b[l][r]);
    }
}
