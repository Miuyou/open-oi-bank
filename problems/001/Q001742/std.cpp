#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
long long s[N][N];
long long get(int x, int y, int u, int v)
{
    if (x > u || y > v)
        return 0;
    return s[u][v] - s[x - 1][v] - s[u][y - 1] + s[x - 1][y - 1];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            scanf("%d", &x);
            s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + x;
        }
    }
    while (q--)
    {
        int x, y, u, v, a, b, c, d;
        scanf("%d%d%d%d%d%d%d%d", &x, &y, &u, &v, &a, &b, &c, &d);
        long long z = get(max(x, a), max(y, b), min(u, c), min(v, d));
        printf("%lld\n", get(x, y, u, v) + get(a, b, c, d) - 2 * z);
    }
}
