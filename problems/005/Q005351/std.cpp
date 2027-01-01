#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
struct node
{
    int x, y;
};
int id[N][N], s[N * N], t[N * N], tot;
queue<node> q;
void bfs(int x, int y)
{
    id[x][y] = ++tot;
    q.push({x, y});
    while (!q.empty())
    {
        auto [u, v] = q.front();
        q.pop();
        for (int i = 0; i < 4; ++i)
        {
            int r = u + dx[i], c = v + dy[i];
            if (a[r][c] == '#')
            {
                ++s[tot];
                if (id[r][c] != tot)
                {
                    id[r][c] = tot;
                    ++t[tot];
                }
            }
            else if (a[r][c] == '.' && !id[r][c])
            {
                id[r][c] = tot;
                q.push({r, c});
            }
        }
    }
}
int main()
{
    int m1;
    cin >> n >> m >> m1;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    while (m1--)
    {
        int x, y;
        cin >> x >> y;
        if (!id[x][y])
            bfs(x, y);
        int k = id[x][y];
        cout << s[k] << " " << t[k] << "\n";
    }
}
