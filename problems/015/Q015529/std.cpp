#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int deg[N], ord[N];
vector<int> g[N];
void topo(int n)
{
    int t = 0;
    for (int i = 1; i <= n; ++i)
        if (deg[i] == 0)
            ord[++t] = i;
    for (int i = 1; i <= t; ++i)
    {
        for (int v : g[ord[i]])
            if (--deg[v] == 0)
                ord[++t] = v;
    }
}
long long a[N], f[N], h[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        ++deg[v];
    }
    topo(n);
    long long total = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = ord[i];
        f[x] += a[x];
        total = max(total, f[x]);
        for (int y : g[x])
            f[y] = max(f[y], f[x]);
    }
    vector<long long> l, r;
    for (int i = n; i; --i)
    {
        int x = ord[i];
        for (int y : g[x])
            h[x] = max(h[x], h[y]);
        h[x] += a[x];
        if (f[x] + h[x] - a[x] == total)
        {
            l.push_back(f[x] - a[x] + 1);
            r.push_back(f[x]);
        }
    }
    sort(l.begin(), l.end());
    sort(r.begin(), r.end());
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] + h[i] - a[i] != total)
        {
            cout << 0;
            continue;
        }
        int start = upper_bound(l.begin(), l.end(), f[i]) - l.begin();
        int end = lower_bound(r.begin(), r.end(), f[i]) - r.begin();
        cout << (start - end == 1);
    }
}
