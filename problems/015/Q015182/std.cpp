#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int fa[N], sz[N], single;
ll a[N], b[N], f[N], ans;
int findroot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findroot(fa[x]);
}
void removegroup(int x)
{
    if (sz[x] == 1)
        --single;
    else
        ans -= f[x];
}
void join(int x, int y)
{
    x = findroot(x);
    y = findroot(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    removegroup(x);
    removegroup(y);
    f[x] = min({f[x], f[y], a[x] + b[y], b[x] + a[y]});
    a[x] = min(a[x], a[y]);
    b[x] = min(b[x], b[y]);
    fa[y] = x;
    sz[x] += sz[y];
    ans += f[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    single = n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        fa[i] = i;
        sz[i] = 1;
        f[i] = 1LL << 60;
    }
    while (q--)
    {
        int u, v;
        cin >> u >> v;
        join(u, v);
        cout << (single ? -1 : ans) << "\n";
    }
}
