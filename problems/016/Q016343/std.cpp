#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int u, v, w;
    bool operator<(const edge &e) const
    {
        return w < e.w;
    }
} e[2 * N];
vector<pair<int, int>> start[N];
int x[N], f[N], sz[N];
int find(int u)
{
    if (u == f[u])
        return u;
    return f[u] = find(f[u]);
}
int main()
{
    int n, m, p;
    cin >> n >> m >> p;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i];
        f[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r, c;
        cin >> l >> r >> c;
        start[l].push_back({c, r});
    }
    for (int i = 1; i <= p; ++i)
        cin >> e[i].u >> e[i].v >> e[i].w;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;
    for (int i = 1; i < n; ++i)
    {
        for (auto v : start[i])
            q.push(v);
        while (!q.empty() && q.top().second <= i)
            q.pop();
        if (!q.empty())
            e[++p] = {i, i + 1, q.top().first + x[i + 1] - x[i]};
    }
    sort(e + 1, e + p + 1);
    int cnt = 0;
    long long ans = 0;
    for (int i = 1; i <= p; ++i)
    {
        int u = find(e[i].u), v = find(e[i].v);
        if (u == v)
            continue;
        if (sz[u] < sz[v])
            swap(u, v);
        f[v] = u;
        sz[u] += sz[v];
        ++cnt;
        ans += e[i].w;
    }
    cout << (cnt == n - 1 ? ans : -1);
}
