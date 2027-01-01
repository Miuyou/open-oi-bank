#include <bits/stdc++.h>
using namespace std;
long long a[1510][1510];
long long get(int x, int y, int u, int v)
{
    if (x > u || y > v)
        return 0;
    return a[u][v] - a[x - 1][v] - a[u][y - 1] + a[x - 1][y - 1];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            scanf("%lld", &a[i][j]);
            a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
        }
    while (q--)
    {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        printf("%lld\n", get(x, y, u, v) - get(x + 1, y + 1, u - 1, v - 1));
    }
}
