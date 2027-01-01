#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int a[N][N], b[N][N];
bool f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j] >> b[i][j];
    int ans = 0;
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            int x = i + a[i][j], y = j + b[i][j];
            bool win = x <= n && y <= m && f[x][y];
            ans += win;
            f[i][j] = !win || f[i + 1][j] || f[i][j + 1];
        }
    }
    cout << ans;
}
