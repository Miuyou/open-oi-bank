#include <bits/stdc++.h>
using namespace std;
const int N = 250000 + 5;
const int L = 0, R = 1;
struct edge
{
    int y, w;
};
struct node
{
    int x, k;
    long long d;
    bool operator<(const node &t) const
    {
        return d > t.d;
    }
};
int n, m, a, b;
vector<edge> g[N];
long long dis[N][2];
priority_queue<node> q;

int id(int i, int j)
{
    return 2 + (i - 1) * (m - 1) + j - 1;
}

void add(int x, int y, int w)
{
    g[x].push_back({y, w});
    g[y].push_back({x, w});
}

void update(int y, int k, long long d)
{
    if (dis[y][k] <= d)
        return;
    dis[y][k] = d;
    q.push({y, k, d});
}

int main()
{
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < m; ++j)
        {
            int w;
            cin >> w;
            int x = i == 1 ? (j < a ? L : R) : id(i - 1, j);
            int y = i == n ? (j < b ? L : R) : id(i, j);
            add(x, y, w);
        }
    }
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int w;
            cin >> w;
            int x = j == 1 ? L : id(i, j - 1);
            int y = j == m ? R : id(i, j);
            add(x, y, w);
        }
    }
    memset(dis, 63, sizeof dis);
    update(L, 0, 0);
    while (!q.empty())
    {
        auto [x, k, d] = q.top();
        q.pop();
        if (d != dis[x][k])
            continue;
        for (auto [y, w] : g[x])
        {
            update(y, k, d + w);
            if (!k)
                update(y, 1, d);
        }
    }
    cout << min(dis[R][0], dis[R][1]);
}
