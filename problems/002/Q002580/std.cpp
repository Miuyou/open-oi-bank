#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[19][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        f[0][i] = 1 << (x - 1);
    }
    for (int k = 1; (1 << k) <= n; ++k)
    {
        int d = 1 << (k - 1);
        for (int i = 1; i + 2 * d - 1 <= n; ++i)
            f[k][i] = f[k - 1][i] | f[k - 1][i + d];
    }
    while (q--)
    {
        int l, k, s = 0;
        scanf("%d%d", &l, &k);
        for (int j = 18; j >= 0; --j)
        {
            if (l + (1 << j) - 1 > n)
                continue;
            int t = s | f[j][l];
            if (__builtin_popcount(t) < k)
            {
                s = t;
                l += 1 << j;
            }
        }
        printf("%d\n", l > n ? -1 : l);
    }
}
