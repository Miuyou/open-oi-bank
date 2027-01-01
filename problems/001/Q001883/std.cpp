#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int f[2][60][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        f[1][0][i] = i;
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        swap(f[1][0][u], f[1][0][v]);
    }
    for (int i = 1; i <= n; ++i)
        f[0][0][f[1][0][i]] = i;
    for (int t = 0; t < 2; ++t)
    {
        for (int j = 1; j < 60; ++j)
        {
            for (int i = 1; i <= n; ++i)
                f[t][j][i] = f[t][j - 1][f[t][j - 1][i]];
        }
    }
    while (q--)
    {
        int t, x;
        long long k;
        scanf("%d%d%lld", &t, &x, &k);
        for (int j = 0; k; ++j, k >>= 1)
            if (k & 1)
                x = f[t - 1][j][x];
        printf("%d\n", x);
    }
}
