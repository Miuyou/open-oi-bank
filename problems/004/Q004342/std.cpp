#include <bits/stdc++.h>
using namespace std;
const int N = 360;
char a[N][N];
int g[N][N], cnt[N][N], vis[N * 2];
int main()
{
    int n, m, k, id = 0, s = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '.')
            {
                ++id;
                for (int y = j - 1; y && a[i][y] == '.'; --y)
                    vis[g[i][y]] = id;
                for (int x = i - 1; x && a[x][j] == '.'; --x)
                    vis[g[x][j]] = id;
                while (vis[g[i][j]] == id)
                    ++g[i][j];
            }
    while (k--)
    {
        int x, y;
        cin >> x >> y;
        ++cnt[x][y];
        s ^= g[x][y];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (cnt[i][j])
            {
                int v = g[i][j] ^ s;
                for (int y = j - 1; y && a[i][y] == '.'; --y)
                    if (g[i][y] == v)
                        ans += cnt[i][j];
                for (int x = i - 1; x && a[x][j] == '.'; --x)
                    if (g[x][j] == v)
                        ans += cnt[i][j];
            }
    cout << ans;
}
