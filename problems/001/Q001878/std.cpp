#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[19][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i];
    int h = 0;
    while ((1 << h) < n)
    {
        for (int i = 1; i <= n; ++i)
            f[h + 1][i] = f[h][f[h][i]];
        h++;
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == y)
        {
            printf("0 %d\n", x);
            continue;
        }
        if (f[h][x] != f[h][y])
        {
            puts("-1 -1");
            continue;
        }
        int t = 0;
        for (int i = h - 1; i >= 0; --i)
        {
            if (f[i][x] != f[i][y])
            {
                x = f[i][x];
                y = f[i][y];
                t += 1 << i;
            }
        }
        printf("%d %d\n", t + 1, f[0][x]);
    }
}
