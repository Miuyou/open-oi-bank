#include <bits/stdc++.h>
using namespace std;
const long long INF = 1LL << 60;
struct Edge
{
    int x, y;
    long long w;
    int from;
};
long long solve(int n, int r, vector<Edge> &e, vector<int> &pre)
{
    pre.assign(n + 1, -1);
    for (int i = 0; i < (int)e.size(); ++i)
    {
        int x = e[i].x, y = e[i].y;
        if (y == r || x == y)
            continue;
        if (pre[y] == -1 || e[i].w < e[pre[y]].w)
            pre[y] = i;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i == r)
            continue;
        if (pre[i] == -1)
            return INF;
        ans += e[pre[i]].w;
    }
    vector<int> vis(n + 1), id(n + 1);
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = i;
        while (x != r && !vis[x])
        {
            vis[x] = i;
            x = e[pre[x]].x;
        }
        if (x == r || vis[x] != i)
            continue;
        ++k;
        int y = x;
        do
        {
            id[y] = k;
            y = e[pre[y]].x;
        } while (y != x);
    }
    if (!k)
        return ans;
    for (int i = 1; i <= n; ++i)
    {
        if (!id[i])
            id[i] = ++k;
    }
    vector<Edge> a;
    for (int i = 0; i < (int)e.size(); ++i)
    {
        int x = e[i].x, y = e[i].y;
        if (y == r || id[x] == id[y])
            continue;
        a.push_back({id[x], id[y], e[i].w - e[pre[y]].w, i});
    }
    vector<int> b;
    long long res = solve(k, id[r], a, b);
    if (res == INF)
        return INF;
    for (int i = 1; i <= k; ++i)
    {
        if (i == id[r])
            continue;
        int j = a[b[i]].from;
        pre[e[j].y] = j;
    }
    return ans + res;
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    vector<Edge> e;
    for (int i = 0; i < m; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        e.push_back({x, y, w, i});
    }
    vector<int> pre;
    long long best = solve(n, r, e, pre);
    vector<long long> ans(m, best);
    for (int i = 1; i <= n; ++i)
    {
        if (i == r)
            continue;
        int k = pre[i];
        vector<Edge> a;
        for (int j = 0; j < m; ++j)
        {
            if (j != k)
                a.push_back(e[j]);
        }
        vector<int> b;
        ans[k] = solve(n, r, a, b);
    }
    for (long long x : ans)
        cout << (x == INF ? -1 : x) << "\n";
}
