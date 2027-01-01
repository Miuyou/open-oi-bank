#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], lo[N], sec[N], fa[N], ord[N];
long long f[N];
vector<int> g[N];
void add(int u, int v)
{
    g[u].push_back(v);
    if (!lo[u] || lo[u] > v)
    {
        sec[u] = lo[u];
        lo[u] = v;
    }
    else if (!sec[u] || sec[u] > v)
        sec[u] = v;
}
int val(int x, int p)
{
    return a[lo[x] == p ? sec[x] : lo[x]];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    ord[1] = 1;
    int cnt = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = ord[i];
        f[1] += val(x, fa[x]);
        for (int y : g[x])
            if (y != fa[x])
            {
                fa[y] = x;
                ord[++cnt] = y;
            }
    }
    for (int i = 2; i <= n; ++i)
    {
        int y = ord[i], x = fa[y];
        f[y] = f[x] - val(x, 0) - val(y, x) + val(x, y) + val(y, 0);
    }
    int ans = 1;
    for (int i = 2; i <= n; ++i)
        if (f[i] > f[ans])
            ans = i;
    cout << f[ans] << " " << ans;
}
