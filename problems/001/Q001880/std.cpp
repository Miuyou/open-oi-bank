#include <bits/stdc++.h>
using namespace std;
const int N = 3000 + 10;
int l[N], r[N], pos[N][N], f[60][N];
char a[N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q >> (a + 1);
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
    {
        pos[i][0] = i;
        for (int j = 1; j <= m; ++j)
        {
            int x = pos[i][j - 1];
            pos[i][j] = a[j] == 'L' ? l[x] : r[x];
        }
        f[0][i] = pos[i][m];
    }
    for (int j = 1; j < 60; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    while (q--)
    {
        int x;
        long long k;
        scanf("%d%lld", &x, &k);
        int t = k % m;
        k /= m;
        for (int j = 0; k; ++j, k >>= 1)
            if (k & 1)
                x = f[j][x];
        printf("%d\n", pos[x][t]);
    }
}
