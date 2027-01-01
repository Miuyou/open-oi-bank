#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
char a[N][N];
bool f[N][N], g[N][N];
int cnt[N * 2];
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    f[0][1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == '.')
                f[i][j] = f[i - 1][j] || f[i][j - 1];
        }
    }
    g[n + 1][m] = 1;
    for (int i = n; i >= 1; --i)
    {
        for (int j = m; j >= 1; --j)
        {
            if (a[i][j] == '.')
                g[i][j] = g[i + 1][j] || g[i][j + 1];
            if (f[i][j] && g[i][j])
                cnt[i + j]++;
        }
    }
    for (int i = 2; i <= n + m; ++i)
        if (cnt[i] == 1)
            ans++;
    cout << ans;
}
