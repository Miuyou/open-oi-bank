#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, id[N][N], cnt[N * N][2], tot;
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
void flood(int i, int j)
{
    queue<pair<int, int>> q;
    q.push({i, j});
    id[i][j] = ++tot;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        cnt[tot][a[x][y] - '0']++;
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (u < 0 || u >= n || v < 0 || v >= m)
                continue;
            if (id[u][v] || a[u][v] == a[x][y])
                continue;
            id[u][v] = tot;
            q.push({u, v});
        }
    }
}
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!id[i][j])
                flood(i, j);
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        --x;
        --y;
        int t = id[x][y], c = a[x][y] - '0';
        printf("%d %d\n", cnt[t][c], cnt[t][c ^ 1]);
    }
}
