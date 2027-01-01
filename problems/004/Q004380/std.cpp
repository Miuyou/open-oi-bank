#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
struct Edge
{
    int to, w;
};
struct Node
{
    long long v;
    int c;
};
vector<Edge> e[N];
Node f[N], g[N];
long long cost;
void dfs(int u, int p)
{
    g[u] = {0, 0};
    Node best = {0, 0};
    for (auto t : e[u])
    {
        int v = t.to;
        if (v == p)
            continue;
        dfs(v, u);
        g[u].v += f[v].v;
        g[u].c += f[v].c;
        Node d = {g[v].v - f[v].v + t.w - cost, g[v].c - f[v].c + 1};
        if (d.v > best.v || (d.v == best.v && d.c > best.c))
            best = d;
    }
    f[u] = {g[u].v + best.v, g[u].c + best.c};
}
int main()
{
    int n, k;
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
        s += abs(w);
    }
    if (!k)
    {
        cout << 0;
        return 0;
    }
    long long l = -2 * s, r = 2 * s;
    cost = l;
    dfs(1, 0);
    if (f[1].c < k)
    {
        cout << "Impossible";
        return 0;
    }
    while (l < r)
    {
        cost = l + (r - l + 1) / 2;
        dfs(1, 0);
        if (f[1].c >= k)
            l = cost;
        else
            r = cost - 1;
    }
    cost = l;
    dfs(1, 0);
    cout << f[1].v + k * l;
}
