#include <bits/stdc++.h>
using namespace std;
const int N = 705;
int a[N][N], p[N][N];
int main()
{
    int n, m, h, w;
    scanf("%d%d%d%d", &n, &m, &h, &w);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    long long s = 0;
    int g = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            int c;
            scanf("%d", &c);
            s += 1LL * a[i][j] * c;
            p[i][j] = p[i - 1][j] + p[i][j - 1] - p[i - 1][j - 1] + c;
            if (i >= h && j >= w)
                g = gcd(g, p[i][j] - p[i - h][j] - p[i][j - w] + p[i - h][j - w]);
        }
    if (g)
        printf("%lld\n", (s % g + g) % g);
    else
        printf("%lld\n", s >= 0 ? s : -1);
}
