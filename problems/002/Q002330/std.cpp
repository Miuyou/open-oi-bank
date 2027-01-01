#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
const long long inf = 1LL << 60;
int a[N][N];
long long f[N][N];
int main()
{
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            scanf("%d", &a[i][j]);
            if (i == 1 && j == 1)
            {
                f[i][j] = a[i][j];
                continue;
            }
            f[i][j] = inf;
            if (i > 1)
                f[i][j] = min(f[i][j], f[i - 1][j] + (a[i - 1][j] ? 0 : a[i][j]));
            if (j > 1)
                f[i][j] = min(f[i][j], f[i][j - 1] + (a[i][j - 1] ? 0 : a[i][j]));
        }
    }
    printf("%lld", f[n][m]);
}
