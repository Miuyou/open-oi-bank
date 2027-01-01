#include <bits/stdc++.h>
using namespace std;
const int N = 80 + 10;
const int M = 300 + 10;
const long long INF = 1LL << 60;
struct Edge
{
    int y, w;
    long long c;
};
vector<Edge> e;
vector<int> v[N];
long long d[N];
int pre[N];
int add(int x, int y, int w, long long c)
{
    int i = e.size();
    e.push_back({y, w, c});
    e.push_back({x, 0, -c});
    v[x].push_back(i);
    v[y].push_back(i + 1);
    return i;
}
bool path(int n, int s, int t)
{
    fill(d, d + n + 1, INF);
    d[s] = 0;
    for (int k = 1; k < n; ++k)
    {
        bool change = false;
        for (int x = 1; x <= n; ++x)
        {
            if (d[x] == INF)
                continue;
            for (int i : v[x])
            {
                int y = e[i].y;
                if (e[i].w && d[y] > d[x] + e[i].c)
                {
                    d[y] = d[x] + e[i].c;
                    pre[y] = i;
                    change = true;
                }
            }
        }
        if (!change)
            break;
    }
    return d[t] != INF;
}
int augment(int s, int t, int lim)
{
    for (int x = t; x != s; x = e[pre[x] ^ 1].y)
        lim = min(lim, e[pre[x]].w);
    for (int x = t; x != s; x = e[pre[x] ^ 1].y)
    {
        e[pre[x]].w -= lim;
        e[pre[x] ^ 1].w += lim;
    }
    return lim;
}
long long cost;
int send(int n, int s, int t, int lim)
{
    int sent = 0;
    while (sent < lim && path(n, s, t))
    {
        int z = augment(s, t, lim - sent);
        cost += z * d[t];
        sent += z;
    }
    return sent;
}
struct Road
{
    int y, id;
};
int a[M], b[M], id[M], bal[N];
vector<Road> g[N];
vector<int> ans;
void dfs(int x)
{
    while (!g[x].empty())
    {
        Road p = g[x].back();
        g[x].pop_back();
        dfs(p.y);
        ans.push_back(p.id);
    }
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int u, w;
        cin >> a[i] >> b[i] >> u >> w;
        id[i] = i;
        if (u > w)
        {
            swap(a[i], b[i]);
            swap(u, w);
            id[i] = -i;
        }
        cost += u;
        ++bal[a[i]];
        --bal[b[i]];
        add(a[i], b[i], 1, w - u);
    }
    --bal[s];
    ++bal[t];
    int src = n + 1, dst = n + 2, need = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (bal[i] % 2)
        {
            cout << "NO";
            return 0;
        }
        if (bal[i] > 0)
        {
            add(src, i, bal[i] / 2, 0);
            need += bal[i] / 2;
        }
        if (bal[i] < 0)
            add(i, dst, -bal[i] / 2, 0);
    }
    if (send(dst, src, dst, need) != need)
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= m; ++i)
    {
        if (e[2 * i - 1].w)
            g[b[i]].push_back({a[i], -id[i]});
        else
            g[a[i]].push_back({b[i], id[i]});
    }
    dfs(s);
    cout << cost << "\n";
    for (int i = m - 1; i >= 0; --i)
        cout << ans[i] << (i == 0 ? '\n' : ' ');
}
