#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
char a[N][N];
int dis[N][N], dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
queue<pair<int, int>> q;
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '*')
                q.push({i, j});
    }
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (dis[x][y] == d)
            continue;
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (a[u][v] != '.')
                continue;
            dis[u][v] = dis[x][y] + 1;
            a[u][v] = '*';
            q.push({u, v});
        }
    }
    int ans = 0, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '.')
            {
                int sum = 0;
                a[i][j] = '#';
                q.push({i, j});
                while (!q.empty())
                {
                    auto [x, y] = q.front();
                    q.pop();
                    ++sum;
                    for (int k = 0; k < 4; ++k)
                    {
                        int u = x + dx[k], v = y + dy[k];
                        if (a[u][v] != '.')
                            continue;
                        a[u][v] = '#';
                        q.push({u, v});
                    }
                }
                if (sum > ans)
                {
                    ans = sum;
                    cnt = 1;
                }
                else if (sum == ans)
                    ++cnt;
            }
    }
    cout << ans << " " << cnt;
}
