#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];

struct state
{
    int x, y, k;
};
int d[N][N][2];
queue<state> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    memset(d, -1, sizeof(d));
    for (int i = 0; i < 2; ++i)
    {
        d[1][1][i] = 0;
        q.push({1, 1, i});
    }
    while (!q.empty())
    {
        auto [x, y, k] = q.front();
        q.pop();
        if (x == n && y == m)
        {
            cout << d[x][y][k];
            return 0;
        }
        for (int i = k * 2; i < k * 2 + 2; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (a[u][v] == '.' && d[u][v][k ^ 1] < 0)
            {
                d[u][v][k ^ 1] = d[x][y][k] + 1;
                q.push({u, v, k ^ 1});
            }
        }
    }
    puts("-1");
}
