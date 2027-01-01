#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
bool a[N][N];
queue<pair<int, int>> q;
int main()
{
    int n, m, ans = -1;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        string s;
        cin >> s;
        for (int j = 0; j < m; ++j)
        {
            if (s[j] == '.')
                continue;
            for (int t = 0; t < 3; ++t)
            {
                int y = s[j] == '/' ? 2 - t : t;
                a[3 * i + 1 + t][3 * j + 1 + y] = true;
            }
        }
    }
    n = n * 3 + 2;
    m = m * 3 + 2;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j])
                continue;
            ans++;
            q.push({i, j});
            a[i][j] = true;
            while (!q.empty())
            {
                auto [x, y] = q.front();
                q.pop();
                for (int k = 0; k < 4; ++k)
                {
                    int u = x + dx[k], v = y + dy[k];
                    if (u < 0 || u >= n || v < 0 || v >= m || a[u][v])
                        continue;
                    a[u][v] = true;
                    q.push({u, v});
                }
            }
        }
    cout << ans;
}
