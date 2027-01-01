#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, c[N * 2];
char a[N][N];
bool f[N][N], g[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    f[1][0] = 1;
    g[n][m + 1] = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            f[i][j] = a[i][j] == '.' && (f[i - 1][j] || f[i][j - 1]);
    if (!f[n][m])
    {
        puts("0");
        return 0;
    }
    for (int i = n; i; --i)
        for (int j = m; j; --j)
        {
            g[i][j] = a[i][j] == '.' && (g[i + 1][j] || g[i][j + 1]);
            if (g[i][j] && f[i][j])
                ++c[i + j];
        }
    int ans = 2;
    for (int i = 3; i < n + m; ++i)
        ans = min(ans, c[i]);
    cout << ans;
}
