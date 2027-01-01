#include <bits/stdc++.h>
using namespace std;
const long long INF = 1LL << 60;
struct Edge
{
    int x, y;
    long long w;
};
long long solve(int n, int r, vector<Edge> &e)
{
    vector<int> pre(n + 1, -1);
    for (int i = 0; i < (int)e.size(); ++i)
    {
        auto [x, y, w] = e[i];
        if (y == r || x == y)
            continue;
        if (pre[y] == -1 || w < e[pre[y]].w)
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
    for (auto [x, y, w] : e)
    {
        if (y == r || id[x] == id[y])
            continue;
        a.push_back({id[x], id[y], w - e[pre[y]].w});
    }
    long long res = solve(k, id[r], a);
    if (res == INF)
        return INF;
    return ans + res;
}
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    int base = n + 1;
    vector<Edge> e;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w, b;
        cin >> x >> y >> w >> b;
        e.push_back({x, y, 1LL * w * base + b});
    }
    long long ans = solve(n, r, e);
    if (ans == INF)
    {
        cout << "NO";
        return 0;
    }
    long long cnt = (ans % base + base) % base;
    cout << (ans - cnt) / base << " " << cnt;
}
