#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
struct node
{
    int x, y;
};
int d[N][N];
vector<node> b[26];
queue<node> q;
void add(int x, int y, int t)
{
    if (!a[x][y] || a[x][y] == '#' || d[x][y] >= 0)
        return;
    d[x][y] = t;
    q.push({x, y});
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] >= 'a')
                b[a[i][j] - 'a'].push_back({i, j});
    memset(d, -1, sizeof(d));
    add(1, 1, 0);
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
            add(x + dx[i], y + dy[i], d[x][y] + 1);
        if (a[x][y] == '.')
            continue;
        int k = a[x][y] - 'a';
        for (auto [u, v] : b[k])
            add(u, v, d[x][y] + 1);
        b[k].clear();
    }
    cout << d[n][m];
}
