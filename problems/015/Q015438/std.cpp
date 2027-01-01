#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int a[N], fa[N], ord[N];
long long d[N], e[N];
vector<pair<int, int>> g[N];
void linkEdge(int x, int y, int w)
{
    g[x].push_back({y, w});
    g[y].push_back({x, w});
}
int farthest(int s, long long f[])
{
    int cnt = 1, ans = s;
    ord[1] = s;
    fa[s] = 0;
    f[s] = 0;
    for (int i = 1; i <= cnt; ++i)
    {
        int x = ord[i];
        if (f[x] > f[ans])
            ans = x;
        for (auto [y, w] : g[x])
            if (y != fa[x])
            {
                fa[y] = x;
                f[y] = f[x] + w;
                ord[++cnt] = y;
            }
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        linkEdge(i, n + i, b);
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        linkEdge(x, y, 1);
    }
    int u = farthest(1, d);
    int v = farthest(u, d);
    farthest(v, e);
    long long ans = 1LL << 60;
    int pos = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t = a[i] + max(d[i], e[i]);
        if (t < ans)
        {
            ans = t;
            pos = i;
        }
    }
    cout << ans << " " << pos;
}
