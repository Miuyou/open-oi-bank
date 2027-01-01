#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, lim, k, d[N], deg[N];
vector<pair<int, int>> g[N], rev[N];
bool a[N], b[N], ok[N];
void visit(int x, int t, vector<pair<int, int>> e[], bool seen[])
{
    fill(seen + 1, seen + n + 1, false);
    queue<int> q;
    q.push(x);
    seen[x] = true;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (auto [v, w] : e[u])
            if (w <= t && !seen[v])
            {
                seen[v] = true;
                q.push(v);
            }
    }
}
bool check(int t, int need)
{
    visit(1, t, g, a);
    if (!a[n])
        return false;
    visit(n, t, rev, b);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        ok[i] = a[i] && b[i];
        cnt += ok[i];
        deg[i] = d[i] = 0;
    }
    for (int i = 1; i <= n; ++i)
        if (ok[i])
        {
            for (auto [v, w] : g[i])
                if (ok[v] && w <= t)
                    ++deg[v];
        }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (ok[i] && !deg[i])
            q.push(i);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        --cnt;
        for (auto [v, w] : g[u])
            if (ok[v] && w <= t)
            {
                d[v] = max(d[v], d[u] + 1);
                if (!--deg[v])
                    q.push(v);
            }
    }
    return cnt > 0 || d[n] >= need;
}
int first(int t)
{
    int l = 0, r = lim + 1;
    while (l < r)
    {
        int mid = (l + r) / 2;
        if (check(mid, t))
            r = mid;
        else
            l = mid + 1;
    }
    return l;
}
int main()
{
    cin >> n >> m >> lim >> k;
    while (m--)
    {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        rev[v].push_back({u, w});
    }
    cout << first(k + 1) - first(k);
}
