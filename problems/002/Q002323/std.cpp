#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int inf = 1000000000;
int f[N][N], g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
            f[i][j] = g[i][j] = inf;
    f[1][1] = g[1][1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j)
        {
            if (s[j - 1] == '#' || (i == 1 && j == 1))
                continue;
            f[i][j] = min(f[i][j - 1], g[i][j - 1] + 1);
            g[i][j] = min(g[i - 1][j], f[i - 1][j] + 1);
        }
    }
    int ans = min(f[n][m], g[n][m]);
    cout << (ans == inf ? -1 : ans);
}
