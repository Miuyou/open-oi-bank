#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[19][N], g[19][N], lg[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        f[0][i] = x + i;
        g[0][i] = x - i;
    }
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
        {
            f[k][i] = max(f[k - 1][i], f[k - 1][i + d]);
            g[k][i] = max(g[k - 1][i], g[k - 1][i + d]);
        }
    }
    while (q--)
    {
        int l, r, p;
        scanf("%d%d%d", &l, &r, &p);
        int x = lg[p - l + 1], y = lg[r - p + 1];
        int a = max(f[x][l], f[x][p - (1 << x) + 1]) - p;
        int b = max(g[y][p], g[y][r - (1 << y) + 1]) + p;
        printf("%d\n", max(a, b));
    }
}
