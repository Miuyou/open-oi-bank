#include <bits/stdc++.h>
using namespace std;
const int N = 510;
struct Line
{
    int p, l, r;
};
Line a[N], b[N];
vector<int> g[N], h[N];
int x[N], y[N];
bool vis[N];
bool augment(int u)
{
    for (int v : g[u])
    {
        if (vis[v])
            continue;
        vis[v] = true;
        if (!y[v] || augment(y[v]))
        {
            x[u] = v;
            y[v] = u;
            return true;
        }
    }
    return false;
}
int forced(int n, vector<int> g[], int a[], int b[])
{
    vector<int> q;
    fill(vis, vis + N, false);
    for (int i = 1; i <= n; ++i)
    {
        if (!a[i])
        {
            vis[i] = true;
            q.push_back(i);
        }
    }
    for (int i = 0; i < int(q.size()); ++i)
    {
        int u = q[i];
        for (int v : g[u])
        {
            if (a[u] != v && b[v] && !vis[b[v]])
            {
                vis[b[v]] = true;
                q.push_back(b[v]);
            }
        }
    }
    return q.size();
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].p >> a[i].l >> a[i].r;
    for (int j = 1; j <= m; ++j)
        cin >> b[j].p >> b[j].l >> b[j].r;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i].l <= b[j].p && b[j].p <= a[i].r && b[j].l <= a[i].p && a[i].p <= b[j].r)
            {
                g[i].push_back(j);
                h[j].push_back(i);
            }
        }
    }
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        fill(vis, vis + N, false);
        if (augment(i))
            ++k;
    }
    int cnt = forced(n, g, x, y) + forced(m, h, y, x);
    cout << n + m - k << " " << cnt;
}
