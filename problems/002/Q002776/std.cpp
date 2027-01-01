#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
deque<int> q;
bool vis[N];
int d[N], p[N], from[N], ans[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, 0});
        v[y].push_back({x, i});
    }
    fill(d + 1, d + n + 1, n + 1);
    d[s] = 0;
    q.push_back(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop_front();
        if (vis[x])
            continue;
        vis[x] = 1;
        for (auto e : v[x])
        {
            int y = e.y, w = d[x] + (e.id != 0);
            if (w >= d[y])
                continue;
            d[y] = w;
            p[y] = x;
            from[y] = e.id;
            if (e.id)
                q.push_back(y);
            else
                q.push_front(y);
        }
    }
    if (!vis[t])
    {
        puts("-1");
        return 0;
    }
    int k = 0;
    for (int x = t; x != s; x = p[x])
        if (from[x])
            ans[++k] = from[x];
    printf("%d\n", k);
    for (int i = 1; i <= k; ++i)
        printf("%d%c", ans[i], i == k ? '\n' : ' ');
}
