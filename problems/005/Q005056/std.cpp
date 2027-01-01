#include <bits/stdc++.h>
using namespace std;
long long s[125][125][125];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= n; ++k)
            {
                scanf("%lld", &s[i][j][k]);
                s[i][j][k] += s[i][j][k - 1];
            }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= n; ++k)
                s[i][j][k] += s[i][j - 1][k];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            for (int k = 1; k <= n; ++k)
                s[i][j][k] += s[i - 1][j][k];
    while (q--)
    {
        int x[2], y[2], z[2];
        scanf("%d%d%d%d%d%d", &x[1], &x[0], &y[1], &y[0], &z[1], &z[0]);
        --x[1];
        --y[1];
        --z[1];
        long long ans = 0;
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                for (int k = 0; k < 2; ++k)
                    ans += (i ^ j ^ k ? -1 : 1) * s[x[i]][y[j]][z[k]];
        printf("%lld\n", ans);
    }
}
