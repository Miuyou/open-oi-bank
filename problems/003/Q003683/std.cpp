#include <bits/stdc++.h>
using namespace std;
const int N = 350 + 10;
const int inf = 1000000000;
int d[N][N], col[N];
vector<int> v[N];
bool dfs(int x, int c)
{
    col[x] = c;
    for (int y : v[x])
    {
        if (col[y] == c)
            return false;
        if (!col[y] && !dfs(y, 3 - c))
            return false;
    }
    return true;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            d[i][j] = i == j ? 0 : inf;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y, t;
        scanf("%d%d%d", &x, &y, &t);
        d[x][y] = min(d[x][y], 1);
        d[y][x] = min(d[y][x], t ? -1 : 1);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if (!dfs(1, 1))
    {
        cout << -1;
        return 0;
    }
    for (int k = 1; k <= n; ++k)
    {
        if (d[k][k] < 0)
        {
            cout << -1;
            return 0;
        }
        for (int i = 1; i <= n; ++i)
        {
            if (d[i][k] == inf)
                continue;
            for (int j = 1; j <= n; ++j)
            {
                if (d[k][j] != inf)
                    d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            ans = max(ans, d[i][j] + 1);
    }
    cout << ans;
}
