#include <bits/stdc++.h>
using namespace std;
const int N = 510;
const long long inf = 1LL << 60;
int b[N][110], a[N][N], w[N][N];
long long f[N], g[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        for (int c = 1; c <= k; ++c)
            cin >> b[i][c];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> w[i][j];
    fill(f + 2, f + m + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        fill(g + 1, g + m + 1, inf);
        for (int c = 1; c <= k; ++c)
        {
            long long t = inf;
            for (int j = 1; j <= m; ++j)
            {
                t = min(t, f[j] + b[i][c]);
                if (a[i][j] != c)
                    t += w[i][j];
                g[j] = min(g[j], t);
            }
        }
        copy(g + 1, g + m + 1, f + 1);
    }
    cout << f[m];
}
