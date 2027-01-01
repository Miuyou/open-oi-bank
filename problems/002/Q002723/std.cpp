#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[18][N], mx[18][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> mx[0][i];
    for (int i = 2; i <= n; ++i)
        cin >> f[0][i];
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int y = f[j - 1][i];
            f[j][i] = f[j - 1][y];
            mx[j][i] = max(mx[j - 1][i], mx[j - 1][y]);
        }
    }
    while (q--)
    {
        int x, k;
        scanf("%d%d", &x, &k);
        for (int j = 17; j >= 0; --j)
            if (mx[j][x] < k)
                x = f[j][x];
        printf("%d\n", x ? x : -1);
    }
}
