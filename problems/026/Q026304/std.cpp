#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int c[N], d[N][N];
vector<int> e[2][N];
queue<pair<int, int>> q;

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> c[i] >> x >> y;
        e[0][x].push_back(i);
        e[1][y].push_back(i);
    }
    memset(d, -1, sizeof(d));
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            if (c[i] != c[j])
            {
                d[i][j] = 0;
                q.push({i, j});
            }
    }
    while (!q.empty())
    {
        auto [u, v] = q.front();
        q.pop();
        for (int k = 0; k < 2; ++k)
        {
            for (int x : e[k][u])
            {
                for (int y : e[k][v])
                    if (d[x][y] == -1)
                    {
                        d[x][y] = d[u][v] + 1;
                        q.push({x, y});
                    }
            }
        }
    }
    int cnt = 0;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (d[i][j] == -1)
                ++cnt;
            else
                ans += d[i][j];
        }
    }
    cout << cnt << ' ' << ans << '\n';
}
