#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[19][N], l[19][N], r[19][N];
bool ok(int i, int s, int x)
{
    return l[i][s] <= x && x <= r[i][s];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &f[0][i], &l[0][i], &r[0][i]);
    int h = 0;
    while ((1 << h) < n)
    {
        for (int i = 1; i <= n; ++i)
        {
            int x = f[h][i];
            f[h + 1][i] = f[h][x];
            l[h + 1][i] = max(l[h][i], l[h][x]);
            r[h + 1][i] = min(r[h][i], r[h][x]);
        }
        h++;
    }
    while (q--)
    {
        int s, x, ans = 0;
        scanf("%d%d", &s, &x);
        if (ok(h, s, x))
        {
            puts("-1 -1");
            continue;
        }
        for (int i = h - 1; i >= 0; --i)
        {
            if (ok(i, s, x))
            {
                ans += 1 << i;
                s = f[i][s];
            }
        }
        printf("%d %d\n", ans, s);
    }
}
