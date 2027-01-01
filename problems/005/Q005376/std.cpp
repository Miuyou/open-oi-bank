#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];

struct node
{
    int x, y, k;
};
queue<node> q;
bool vis[N][N][4], stop[N][N], seen[N][N];
void add(int x, int y, int k)
{
    if (vis[x][y][k])
        return;
    vis[x][y][k] = 1;
    seen[x][y] = 1;
    q.push({x, y, k});
}
void rest(int x, int y)
{
    if (stop[x][y])
        return;
    stop[x][y] = 1;
    for (int i = 0; i < 4; ++i)
        add(x, y, i);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    rest(1, 1);
    while (!q.empty())
    {
        auto [x, y, k] = q.front();
        q.pop();
        int u = x + dx[k], v = y + dy[k];
        if (a[u][v] == '.')
            add(u, v, k);
        else
            rest(x, y);
    }
    int s = 0, t = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            s += seen[i][j];
            t += stop[i][j];
        }
    cout << s << " " << t;
}
