#include <bits/stdc++.h>
using namespace std;
long long a[2010][2010];
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%lld", &a[i + j][i - j + m]);
    int t = n + m;
    for (int i = 1; i <= t; ++i)
        for (int j = 1; j <= t; ++j)
            a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1];
    while (q--)
    {
        int x, y, d;
        cin >> x >> y >> d;
        int p = x + y, b = x - y + m;
        int l = max(0, p - d - 1), r = min(t, p + d), u = max(0, b - d - 1), v = min(t, b + d);
        printf("%lld\n", a[r][v] - a[r][u] - a[l][v] + a[l][u]);
    }
}
