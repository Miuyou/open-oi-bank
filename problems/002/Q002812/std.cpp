#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const int mod = 1000000007;
const long long inf = 1LL << 60;
int n, m, q, a[N], cnt[N][N], freecnt[N][N];
long long d[N][N], best[N][N];
void add(int x, int y, long long t, int c)
{
    if (t < d[x][y])
    {
        d[x][y] = t;
        cnt[x][y] = c;
    }
    else if (t == d[x][y])
        cnt[x][y] = (cnt[x][y] + c) % mod;
}
void solve(int type)
{
    for (int k = 1; k <= n; ++k)
    {
        if (a[k] != type)
            continue;
        for (int i = 1; i <= n; ++i)
        {
            if (i == k || d[i][k] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (j == k || d[k][j] == inf)
                    continue;
                int c = 1LL * cnt[i][k] * cnt[k][j] % mod;
                add(i, j, d[i][k] + d[k][j], c);
            }
        }
    }
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        for (int j = 1; j <= n; ++j)
            d[i][j] = (i == j ? 0 : inf);
        cnt[i][i] = 1;
    }
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        add(x, y, w, 1);
    }
    solve(0);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            best[i][j] = d[i][j];
            freecnt[i][j] = cnt[i][j];
        }
    }
    solve(1);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int ans = cnt[x][y];
        if (d[x][y] == best[x][y])
            ans = (ans - freecnt[x][y] + mod) % mod;
        printf("%d\n", ans);
    }
}
