#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
struct node
{
    int x, y;
};
int d[N][N], k;
queue<node> q;
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    memset(d, -1, sizeof(d));
    d[1][1] = 0;
    q.push({1, 1});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
            for (int j = 1; j <= k; ++j)
            {
                int u = x + dx[i] * j, v = y + dy[i] * j;
                if (a[u][v] != '.')
                    break;
                if (d[u][v] >= 0 && d[u][v] <= d[x][y])
                    break;
                if (d[u][v] != -1)
                    continue;
                d[u][v] = d[x][y] + 1;
                q.push({u, v});
            }
    }
    cout << d[n][m];
}
