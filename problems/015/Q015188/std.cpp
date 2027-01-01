#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], sz[N], c[N], u[N], v[N], k[N];
bool off[N];
long long w[N], ans[N], sum;
int findroot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findroot(fa[x]);
}
void join(int x, int y)
{
    x = findroot(x);
    y = findroot(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    if (c[x] == 3)
        sum -= w[x];
    if (c[y] == 3)
        sum -= w[y];
    fa[y] = x;
    sz[x] += sz[y];
    c[x] |= c[y];
    w[x] += w[y];
    if (c[x] == 3)
        sum += w[x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i] >> c[i];
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i <= m; ++i)
        cin >> u[i] >> v[i];
    for (int i = 1; i <= q; ++i)
    {
        cin >> k[i];
        off[k[i]] = true;
    }
    for (int i = 1; i <= m; ++i)
        if (!off[i])
            join(u[i], v[i]);
    for (int i = q; i >= 1; --i)
    {
        ans[i] = sum;
        join(u[k[i]], v[k[i]]);
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
