#include <bits/stdc++.h>
using namespace std;
const int N = 710;
int n, m, d[N][N][4];
int dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
int sx, sy, tx, ty;
string a[N];
void read()
{
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'S')
                sx = i, sy = j;
            if (a[i][j] == 'T')
                tx = i, ty = j;
        }
    }
}
bool valid(int x, int y)
{
    return x >= 0 && x < n && y >= 0 && y < m && a[x][y] != '#';
}
struct node
{
    int x, y, k;
};
queue<node> q;
void add(int x, int y, int k, int t)
{
    if (!valid(x, y) || d[x][y][k] != -1)
        return;
    d[x][y][k] = t;
    q.push({x, y, k});
}
int main()
{
    read();
    memset(d, -1, sizeof(d));
    add(sx, sy, 1, 0);
    while (!q.empty())
    {
        auto [x, y, k] = q.front();
        q.pop();
        int t = d[x][y][k] + 1;
        add(x, y, (k + 1) % 4, t);
        add(x, y, (k + 3) % 4, t);
        add(x + dx[k], y + dy[k], k, t);
    }
    cout << d[tx][ty][0];
}
