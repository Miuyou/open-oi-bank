#include <bits/stdc++.h>
using namespace std;
int n, m, ans;
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
bool vis[15][15];
string a[15], s;
void dfs(int x, int y, int k)
{
    if (a[x][y] != s[k])
        return;
    if (k + 1 == (int)s.size())
    {
        ans++;
        return;
    }
    vis[x][y] = true;
    for (int i = 0; i < 4; ++i)
    {
        int u = x + dx[i], v = y + dy[i];
        if (u < 0 || u >= n || v < 0 || v >= m || vis[u][v])
            continue;
        dfs(u, v, k + 1);
    }
    vis[x][y] = false;
}
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    cin >> s;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            dfs(i, j, 0);
    cout << ans;
}
