#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[18][N], g[18][N], lg[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &f[0][i]);
        g[0][i] = f[0][i];
    }
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
        {
            f[k][i] = f[k - 1][i] & f[k - 1][i + d];
            g[k][i] = g[k - 1][i] | g[k - 1][i + d];
        }
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int k = lg[r - l + 1];
        int x = f[k][l] & f[k][r - (1 << k) + 1];
        int y = g[k][l] | g[k][r - (1 << k) + 1];
        printf("%d\n", 1 << __builtin_popcount(x ^ y));
    }
}
