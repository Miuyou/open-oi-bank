#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
int n, m, d[N];
bool a[N][N];
int bfs(int t)
{
    queue<int> q;
    memset(d, -1, sizeof(d));
    d[1] = 0;
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y = 1; y <= n; ++y)
            if (a[x][y] == t && d[y] < 0)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
    }
    return d[n];
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        a[x][y] = a[y][x] = 1;
    }
    cout << bfs(1) << " " << bfs(0);
}
