#include <bits/stdc++.h>
using namespace std;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
int n, m, k;
struct board
{
    string a[6];
    bool vis[6][6], near[5];
    void mark(int x, int y)
    {
        vis[x][y] = true;
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 0 || u >= n || v < 0 || v >= m || vis[u][v])
                continue;
            if (a[u][v] == a[x][y])
                mark(u, v);
            else
                near[a[u][v] - '0'] = true;
        }
    }
};
bool dfs(board b, int left)
{
    memset(b.vis, 0, sizeof(b.vis));
    memset(b.near, 0, sizeof(b.near));
    b.mark(0, 0);
    bool color[5] = {};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!b.vis[i][j])
                color[b.a[i][j] - '0'] = true;
    int h = count(color, color + 5, true);
    if (!h)
        return true;
    if (h > left)
        return false;
    for (int c = 0; c < 5; ++c)
    {
        if (!b.near[c])
            continue;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                if (b.vis[i][j])
                    b.a[i][j] = '0' + c;
        if (dfs(b, left - 1))
            return true;
    }
    return false;
}
int main()
{
    board b{};
    cin >> n >> m >> k;
    for (int i = 0; i < n; ++i)
        cin >> b.a[i];
    for (int i = 0; i <= k; ++i)
        if (dfs(b, i))
        {
            cout << i;
            return 0;
        }
    cout << -1;
}
