#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
long long a[N][N], b[N][N];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int v;
            scanf("%d", &v);
            a[i][j] = a[i - 1][j - 1] + v;
            b[i][j] = b[i - 1][j + 1] + v;
        }
    }
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        int l = min({k, x - 1, y - 1}), r = min({k, n - x, m - y});
        long long ans = a[x + r][y + r] - a[x - l - 1][y - l - 1];
        l = min({k, x - 1, m - y});
        r = min({k, n - x, y - 1});
        ans += b[x + r][y - r] - b[x - l - 1][y + l + 1];
        ans -= a[x][y] - a[x - 1][y - 1];
        printf("%lld\n", ans);
    }
}
