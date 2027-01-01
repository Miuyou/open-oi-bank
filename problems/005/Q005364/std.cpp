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
bool work(int i, int j)
{
    int t = 0, l = j, r = j, d = i;
    q.push({i, j});
    a[i][j] = '.';
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        ++t;
        l = min(l, y);
        r = max(r, y);
        d = max(d, x);
        for (int k = 0; k < 4; ++k)
        {
            int u = x + dx[k], v = y + dy[k];
            if (a[u][v] == '#')
            {
                a[u][v] = '.';
                q.push({u, v});
            }
        }
    }
    return t == (r - l + 1) * (d - i + 1);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    int x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#')
            {
                if (work(i, j))
                    ++x;
                else
                    ++y;
            }
    cout << x << " " << y;
}
