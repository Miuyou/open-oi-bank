#include <bits/stdc++.h>
using namespace std;
const int N = 400 + 10;
const long long inf = 1LL << 60;
int lo[N][N];
long long d[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            d[i][j] = (i == j ? 0 : inf);
            lo[i][j] = (i != j);
        }
    }
    while (m--)
    {
        int x, y, l, r;
        scanf("%d%d%d%d", &x, &y, &l, &r);
        lo[x][y] = lo[y][x] = max(lo[x][y], l);
        if (r >= 0)
            d[x][y] = d[y][x] = min(d[x][y], (long long)r);
    }
    for (int k = 1; k <= n; ++k)
    {
        for (int i = 1; i <= n; ++i)
        {
            for (int j = 1; j <= n; ++j)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        }
    }
    long long ans = 0;
    bool large = false;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i; j <= n; ++j)
        {
            if (d[i][j] < lo[i][j])
            {
                puts("NO");
                return 0;
            }
            if (d[i][j] == inf)
                large = true;
            else
                ans += d[i][j];
        }
    }
    if (large)
        cout << "INF";
    else
        cout << ans;
}
