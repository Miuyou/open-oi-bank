#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1000000000000000000LL;
long long f[N][N], g[N][N];
char a[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
            f[i][j] = g[i][j] = -inf;
    g[0][1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            if (a[i][j] == '#')
                continue;
            f[i][j] = max(f[i][j - 1], g[i - 1][j]);
            g[i][j] = g[i][j - 1];
            if (f[i][j] != -inf)
                g[i][j] = max(g[i][j], f[i][j] + x);
        }
    }
    if (g[n][m] == -inf)
        cout << "IMPOSSIBLE";
    else
        cout << g[n][m];
}
