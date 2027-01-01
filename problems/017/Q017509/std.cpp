#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
const long long inf = 1LL << 60;
int p[N], c[N], w[N], col[N];
long long f[N], g[N];
long long get(int u, int x)
{
    return col[u] == x ? g[u] : f[u];
}
void add(int u, int x, long long v)
{
    if (col[u] == x)
        f[u] = max(f[u], v);
    else if (v > f[u])
    {
        g[u] = f[u];
        f[u] = v;
        col[u] = x;
    }
    else
        g[u] = max(g[u], v);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        g[i] = -inf;
    }
    for (int i = 2; i <= n; ++i)
        cin >> p[i] >> c[i] >> w[i];
    long long ans = -inf;
    for (int v = n; v > 1; --v)
    {
        int u = p[v];
        long long s = get(v, c[v]) - w[v];
        ans = max(ans, get(u, c[v]) + s);
        add(u, c[v], s);
    }
    cout << ans;
}
