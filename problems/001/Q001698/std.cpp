#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int a[N][N], n, m, high, low;
bool vis[N][N];
queue<pair<int, int>> q;
void fillblock(int x, int y)
{
    bool up = false, down = false;
    q.push({x, y});
    vis[x][y] = true;
    while (!q.empty())
    {
        auto [i, j] = q.front();
        q.pop();
        for (int u = i - 1; u <= i + 1; ++u)
            for (int v = j - 1; v <= j + 1; ++v)
            {
                if (u < 1 || u > n || v < 1 || v > m)
                    continue;
                if (a[u][v] > a[i][j])
                    up = true;
                else if (a[u][v] < a[i][j])
                    down = true;
                else if (!vis[u][v])
                {
                    vis[u][v] = true;
                    q.push({u, v});
                }
            }
    }
    if (!up)
        high++;
    if (!down)
        low++;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (!vis[i][j])
                fillblock(i, j);
    cout << high << " " << low;
}
