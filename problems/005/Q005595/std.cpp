#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m, d[N][N];
bool a[N][N];
struct edge
{
    int y, w;
};
struct node
{
    int x, y;
};
vector<edge> v[N], u[N];
queue<node> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        u[y].push_back({x, w});
        a[x][y] = 1;
    }
    memset(d, -1, sizeof(d));
    d[1][n] = 0;
    q.push({1, n});
    int ans = INT_MAX;
    while (!q.empty())
    {
        auto [x, y] = q.front();
        q.pop();
        if (x == y)
            ans = min(ans, d[x][y]);
        if (a[x][y])
            ans = min(ans, d[x][y] + 1);
        for (auto e : v[x])
            for (auto f : u[y])
            {
                if (e.w != f.w || d[e.y][f.y] != -1)
                    continue;
                d[e.y][f.y] = d[x][y] + 2;
                q.push({e.y, f.y});
            }
    }
    cout << (ans == INT_MAX ? -1 : ans);
}
