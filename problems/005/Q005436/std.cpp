#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, k, q, a[N];
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N], f[N];
void dfs(int x, int p, long long s)
{
    d[x] = s;
    for (auto [y, w] : v[x])
        if (y != p)
            dfs(y, x, s + w);
}
int far(int x)
{
    dfs(x, 0, 0);
    int u = a[1];
    for (int i = 2; i <= k; ++i)
        if (d[a[i]] > d[u])
            u = a[i];
    return u;
}
int main()
{
    scanf("%d%d%d", &n, &k, &q);
    for (int i = 1; i <= k; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    int x = far(1), y = far(x);
    copy(d + 1, d + n + 1, f + 1);
    dfs(y, 0, 0);
    for (int i = 1; i <= n; ++i)
        f[i] = max(f[i], d[i]);
    sort(f + 1, f + n + 1);
    while (q--)
    {
        long long r;
        scanf("%lld", &r);
        printf("%d\n", int(upper_bound(f + 1, f + n + 1, r) - f - 1));
    }
}
