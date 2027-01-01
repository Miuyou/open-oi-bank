#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, d[N][N], cnt[N * N];
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
queue<pair<int, int>> q;
int main()
{
    int t;
    cin >> n >> m >> t;
    memset(d, -1, sizeof(d));
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
            if (a[i][j] == 'S')
                d[i][j] = 0, q.push({i, j});
    }
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (a[x][y] == 'H')
            cnt[d[x][y]]++;
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 0 || u >= n || v < 0 || v >= m || a[u][v] == '#' || d[u][v] >= 0)
                continue;
            d[u][v] = d[x][y] + 1;
            q.push({u, v});
        }
    }
    for (int i = 1; i < n * m; ++i)
        cnt[i] += cnt[i - 1];
    while (t--)
    {
        int b;
        scanf("%d", &b);
        printf("%d\n", cnt[min(b, n * m - 1)]);
    }
}
