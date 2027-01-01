#include <bits/stdc++.h>
using namespace std;
int p[520][520];
double f[520], g[520];
int main()
{
    int h, x;
    cin >> h >> x;
    int n = 1 << h;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = 1;
        for (int j = 1; j <= n; ++j)
            scanf("%d", &p[i][j]);
    }
    for (int d = 1; d < n; d *= 2)
    {
        for (int i = 1; i <= n; ++i)
            g[i] = 0;
        for (int l = 1; l <= n; l += 2 * d)
        {
            for (int i = l; i < l + d; ++i)
            {
                for (int j = l + d; j < l + 2 * d; ++j)
                {
                    double w = f[i] * f[j] / 100;
                    g[i] += w * p[i][j];
                    g[j] += w * p[j][i];
                }
            }
        }
        for (int i = 1; i <= n; ++i)
            f[i] = g[i];
    }
    printf("%.12f\n", f[x]);
}
