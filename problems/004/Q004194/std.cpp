#include <bits/stdc++.h>
using namespace std;
int fa[200010], sz[200010];
int find(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = find(fa[x]);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        fa[i] = i, sz[i] = 1;
    while (m--)
        for (int i = 1; i <= n; ++i)
        {
            int x;
            scanf("%d", &x);
            int u = find(i), v = find(x);
            if (u == v)
                continue;
            if (sz[u] < sz[v])
                swap(u, v);
            fa[v] = u;
            sz[u] += sz[v];
        }
    int cnt = 0, mx = 0, fixed = 0;
    for (int i = 1; i <= n; ++i)
        if (fa[i] == i)
        {
            cnt++;
            mx = max(mx, sz[i]);
            if (sz[i] == 1)
                fixed++;
        }
    cout << cnt << " " << mx << " " << fixed;
}
