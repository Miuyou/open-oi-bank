#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
vector<int> e[4 * N];
int u[N], v[N], fa[N], sz[N], cyc[N], ans[N];
long long inv[N], prod = 1;
struct change
{
    int x, y, c;
} st[N];
int top;
int find(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
int ways(int x)
{
    return cyc[x] ? 2 : sz[x];
}
void join(int a, int b)
{
    int x = find(a), y = find(b);
    if (x == y)
    {
        if (cyc[x])
        {
            prod = 0;
            return;
        }
        st[++top] = {x, 0, 0};
        prod = prod * inv[sz[x]] % mod * 2 % mod;
        cyc[x] = 1;
        return;
    }
    if (cyc[x] && cyc[y])
    {
        prod = 0;
        return;
    }
    if (sz[x] < sz[y])
        swap(x, y);
    st[++top] = {x, y, cyc[x]};
    prod = prod * inv[ways(x)] % mod * inv[ways(y)] % mod;
    fa[y] = x;
    sz[x] += sz[y];
    cyc[x] += cyc[y];
    prod = prod * ways(x) % mod;
}
void add(int p, int l, int r, int x, int y, int id)
{
    if (x <= l && r <= y)
    {
        e[p].push_back(id);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(p * 2, l, mid, x, y, id);
    if (y > mid)
        add(p * 2 + 1, mid + 1, r, x, y, id);
}
void dfs(int p, int l, int r)
{
    int old = top;
    long long val = prod;
    for (int i : e[p])
    {
        join(u[i], v[i]);
        if (!prod)
            break;
    }
    if (prod)
    {
        if (l == r)
            ans[l] = prod;
        else
        {
            int mid = (l + r) / 2;
            dfs(p * 2, l, mid);
            dfs(p * 2 + 1, mid + 1, r);
        }
    }
    while (top > old)
    {
        auto [x, y, c] = st[top--];
        cyc[x] = c;
        if (y)
        {
            sz[x] -= sz[y];
            fa[y] = y;
        }
    }
    prod = val;
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    inv[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
        if (i > 1)
            inv[i] = mod - mod / i * inv[mod % i] % mod;
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> u[i] >> v[i] >> l >> r;
        add(1, 1, t, l, r, i);
    }
    dfs(1, 1, t);
    for (int i = 1; i <= t; ++i)
        cout << ans[i] << (i == t ? "\n" : " ");
}
