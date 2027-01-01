#include <bits/stdc++.h>
using namespace std;
int c[605][605], p[605][605], q[605][605];
double f[605][605];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%d%d%d", &c[i][j], &p[i][j], &q[i][j]);
    }
    for (int i = n; i; --i)
    {
        for (int j = m; j; --j)
        {
            if (i == n && j == m)
                continue;
            double x = 100 * c[i][j] + p[i][j] * f[i][j + 1] + q[i][j] * f[i + 1][j];
            f[i][j] = x / (p[i][j] + q[i][j]);
        }
    }
    printf("%.12f\n", f[1][1]);
}
