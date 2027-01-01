#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], cnt[N], f[18][N];
int main()
{
    int n, k, q;
    cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int r = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (r < n && (c < k || cnt[a[r + 1]]))
        {
            r++;
            if (!cnt[a[r]]++)
                c++;
        }
        f[0][i] = r + 1;
        if (!--cnt[a[i]])
            c--;
    }
    f[0][n + 1] = n + 1;
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n + 1; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    while (q--)
    {
        int x, y, ans = 0;
        scanf("%d%d", &x, &y);
        for (int j = 17; j >= 0; --j)
        {
            if (f[j][x] <= y)
            {
                x = f[j][x];
                ans += 1 << j;
            }
        }
        printf("%d\n", ans + 1);
    }
}
