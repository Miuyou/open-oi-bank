#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
char a[N][N];

int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};

struct node
{
    int x, y;
};
queue<node> q;
void add(int x, int y)
{
    if (a[x][y] == '.')
    {
        a[x][y] = '#';
        q.push({x, y});
    }
}
int bfs()
{
    int t = 0;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        ++t;
        for (int i = 0; i < 4; ++i)
            add(x + dx[i], y + dy[i]);
    }
    return t;
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        add(i, 1);
        add(i, m);
    }
    for (int i = 1; i <= m; ++i)
    {
        add(1, i);
        add(n, i);
    }
    bfs();
    int cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '.')
            {
                ++cnt;
                add(i, j);
                sum += bfs();
            }
    cout << cnt << " " << sum;
}
