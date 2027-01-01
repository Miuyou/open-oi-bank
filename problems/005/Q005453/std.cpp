#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, q, sz[N], rt, best;
struct edge
{
    int y, w;
};
vector<edge> v[N];
bool vis[N];
void get(int x, int p, int m)
{
    int mx = 0;
    sz[x] = 1;
    for (auto [y, w] : v[x])
        if (y != p && !vis[y])
        {
            get(y, x, m);
            mx = max(mx, sz[y]);
            sz[x] += sz[y];
        }
    mx = max(mx, m - sz[x]);
    if (mx < best)
    {
        best = mx;
        rt = x;
    }
}
void read()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
}

vector<pair<int, long long>> a[N];
set<pair<long long, int>> s[N];
bool on[N];
void dfs(int x, int p, long long d)
{
    a[x].push_back({rt, d});
    sz[x] = 1;
    for (auto [y, w] : v[x])
        if (!vis[y] && y != p)
        {
            dfs(y, x, d + w);
            sz[x] += sz[y];
        }
}
void work(int u, int m)
{
    best = m + 1;
    get(u, 0, m);
    int x = rt;
    dfs(x, 0, 0);
    vis[x] = 1;
    for (auto [y, w] : v[x])
        if (!vis[y])
            work(y, sz[y]);
}
int main()
{
    read();
    work(1, n);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            on[x] ^= 1;
            for (auto [y, w] : a[x])
            {
                if (on[x])
                    s[y].insert({w, x});
                else
                    s[y].erase({w, x});
            }
        }
        else
        {
            pair<long long, int> ans = {1LL << 60, -1};
            for (auto [y, w] : a[x])
                if (!s[y].empty())
                {
                    auto [d, z] = *s[y].begin();
                    ans = min(ans, make_pair(d + w, z));
                }
            if (ans.second < 0)
                puts("-1 -1");
            else
                printf("%lld %d\n", ans.first, ans.second);
        }
    }
}
