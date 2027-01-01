#include <bits/stdc++.h>
using namespace std;
const int N = 120 + 10;
const long long inf = 1LL << 60;
long long d[N][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            d[i][j] = i == j ? 0 : inf;
    }
    long long ans = 0;
    while (q--)
    {
        int x, y;
        long long w;
        scanf("%d%d%lld", &x, &y, &w);
        if (d[y][x] != inf && d[y][x] + w < 0)
        {
            printf("0 %lld\n", ans);
            continue;
        }
        for (int i = 1; i <= n; ++i)
        {
            if (d[i][x] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (d[y][j] == inf)
                    continue;
                d[i][j] = min(d[i][j], d[i][x] + w + d[y][j]);
                ans = max(ans, -d[i][j]);
            }
        }
        printf("1 %lld\n", ans);
    }
}
