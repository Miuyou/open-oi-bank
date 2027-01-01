#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int n, m, d[N][N];
bool a[N][N];
vector<int> v[N];
void bfs(int s)
{
    queue<int> q;
    q.push(s);
    memset(d[s], -1, sizeof(d[s]));
    d[s][s] = 0;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            if (d[s][y] < 0)
            {
                d[s][y] = d[s][x] + 1;
                q.push(y);
            }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = a[y][x] = 1;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    bfs(1);
    bfs(n);
    int s = 0, t = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (!a[i][j])
            {
                int z = min(d[1][i] + d[n][j], d[1][j] + d[n][i]) + 1;
                if (z < d[1][n])
                    s++;
                if (z == d[1][n])
                    t++;
            }
    cout << s << " " << t;
}
