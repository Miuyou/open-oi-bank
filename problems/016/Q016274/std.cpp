#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, m, fa[N], sz[N];
int find(int x)
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}
long long f(long long x)
{
    return x * (x - 1) / 2 * (n - x);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    long long ans = 0;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        u = find(u);
        v = find(v);
        if (u != v)
        {
            if (sz[u] < sz[v])
                swap(u, v);
            ans -= f(sz[u]) + f(sz[v]);
            fa[v] = u;
            sz[u] += sz[v];
            ans += f(sz[u]);
        }
        cout << ans << "\n";
    }
}
