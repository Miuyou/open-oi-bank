#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
    bool operator<(const edge &t) const
    {
        return w > t.w;
    }
};
vector<edge> v[N];
priority_queue<edge> q;
int p[N], d[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    fill(d + 1, d + n + 1, INT_MAX);
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        while (!q.empty() && vis[q.top().y])
            q.pop();
        if (i > 1 && (q.empty() || q.top().w != d[x]))
        {
            cout << i;
            return 0;
        }
        vis[x] = true;
        for (auto e : v[x])
        {
            if (vis[e.y])
                continue;
            d[e.y] = min(d[e.y], e.w);
            q.push(e);
        }
    }
    cout << 0;
}
