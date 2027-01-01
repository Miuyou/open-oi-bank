#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int h, w, d[N][N], dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
char a[N][N], b[] = "UDLR";
bool vis[N][N];
struct node
{
    int x, y;
};
deque<node> q;
int main()
{
    cin >> h >> w;
    for (int i = 1; i <= h; ++i)
        cin >> (a[i] + 1);
    memset(d, 63, sizeof(d));
    d[1][1] = 0;
    q.push_back({1, 1});
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop_front();
        if (vis[x][y])
            continue;
        vis[x][y] = 1;
        for (int i = 0; i < 4; ++i)
        {
            int u = x + dx[i], v = y + dy[i];
            if (u < 1 || v < 1 || u > h || v > w)
                continue;
            int c = a[x][y] != b[i];
            if (d[u][v] <= d[x][y] + c)
                continue;
            d[u][v] = d[x][y] + c;
            if (c)
                q.push_back({u, v});
            else
                q.push_front({u, v});
        }
    }
    cout << d[h][w];
}
