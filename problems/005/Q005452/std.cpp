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

int f[1000010], c[1000010], ans = INT_MAX;
long long ways;
vector<pair<int, int>> a;
void dfs(int x, int p, int d, int h)
{
    sz[x] = 1;
    if (d <= q)
        a.push_back({d, h});
    for (auto [y, w] : v[x])
        if (!vis[y] && y != p)
        {
            dfs(y, x, min(q + 1, d + w), h + 1);
            sz[x] += sz[y];
        }
}
void work(int u, int m)
{
    best = m + 1;
    get(u, 0, m);
    int x = rt;
    vis[x] = 1;
    vector<int> used;
    f[0] = 0;
    c[0] = 1;
    for (auto [y, w] : v[x])
        if (!vis[y])
        {
            a.clear();
            dfs(y, x, w, 1);
            for (auto [d, h] : a)
                if (c[q - d])
                {
                    int k = h + f[q - d];
                    if (k < ans)
                    {
                        ans = k;
                        ways = 0;
                    }
                    if (k == ans)
                        ways += c[q - d];
                }
            for (auto [d, h] : a)
            {
                if (!c[d])
                    used.push_back(d);
                if (!c[d] || f[d] > h)
                {
                    f[d] = h;
                    c[d] = 0;
                }
                if (f[d] == h)
                    ++c[d];
            }
        }
    for (int i : used)
        c[i] = 0;
    for (auto [y, w] : v[x])
        if (!vis[y])
            work(y, sz[y]);
}
int main()
{
    read();
    work(1, n);
    if (!ways)
        cout << "-1 0";
    else
        cout << ans << " " << ways;
}
