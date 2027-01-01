#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
string a[N];
int dx[] = {1, 0, 0, -1}, dy[] = {0, -1, 1, 0};
queue<pair<int, int>> q;
int main()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    int cnt = 0, sum = 0;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] != '.')
                continue;
            q.push({i, j});
            a[i][j] = '#';
            int area = 0, door = 0;
            while (!q.empty())
            {
                auto [x, y] = q.front();
                q.pop();
                area++;
                for (int k = 0; k < 4; ++k)
                {
                    int u = x + dx[k], v = y + dy[k];
                    if (u < 0 || u >= n || v < 0 || v >= m)
                    {
                        door++;
                        continue;
                    }
                    if (a[u][v] == '#')
                        continue;
                    a[u][v] = '#';
                    q.push({u, v});
                }
            }
            if (door == 1)
                cnt++, sum += area;
        }
    cout << cnt << " " << sum;
}
