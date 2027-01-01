#include <bits/stdc++.h>
using namespace std;

struct Info
{
    int d, id;
};
int n;
map<pair<int, int>, Info> f[2];
queue<pair<int, int>> q[2];

void add(int b, int x, int y, int d, int id)
{
    if (f[b].count({x, y}))
        return;
    f[b][{x, y}] = {d, id};
    q[b].push({x, y});
}

void bfs(int b, int h)
{
    while (!q[b].empty())
    {
        auto [x, y] = q[b].front();
        q[b].pop();
        auto [d, id] = f[b][{x, y}];
        if (d == h)
            continue;
        if (b == 0)
        {
            add(b, (x + y) % n, y, d + 1, id);
            add(b, x, (x + y) % n, d + 1, id);
            add(b, (x + 1) % n, y, d + 1, id);
        }
        else
        {
            add(b, (x - y + n) % n, y, d + 1, id);
            add(b, x, (y - x + n) % n, d + 1, id);
            add(b, (x - 1 + n) % n, y, d + 1, id);
        }
    }
}

int main()
{
    int m, k, x, y;
    cin >> n >> m >> k >> x >> y;
    add(0, x, y, 0, 0);
    for (int i = 1; i <= m; ++i)
    {
        cin >> x >> y;
        add(1, x, y, 0, i);
    }
    bfs(0, (k + 1) / 2);
    bfs(1, k / 2);
    int ans = k + 1, id = 0;
    for (auto [p, a] : f[0])
    {
        auto it = f[1].find(p);
        if (it == f[1].end())
            continue;
        auto [d, i] = it->second;
        d += a.d;
        if (d < ans || (d == ans && i < id))
            ans = d, id = i;
    }
    if (ans > k)
        cout << -1;
    else
        cout << ans << " " << id;
}
