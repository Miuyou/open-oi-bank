#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[19][N], lg[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &f[0][i]);
    for (int i = 2; i <= n; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[n]; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = max(f[k - 1][i], f[k - 1][i + d]);
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        if (l + 1 == r)
        {
            puts("0");
            continue;
        }
        int k = lg[r - l - 1];
        int h = max(f[k][l + 1], f[k][r - (1 << k)]);
        printf("%d\n", max(0, h + 1 - min(f[0][l], f[0][r])));
    }
}
