#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int n, m, q, fa[N], sz[N], d[N], a[N], b[N], pw[N], st[N], top;
vector<int> v[N * 4];
void add(int p, int l, int r, int x, int y, int i)
{
    if (x <= l && r <= y)
    {
        v[p].push_back(i);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(p * 2, l, mid, x, y, i);
    if (y > mid)
        add(p * 2 + 1, mid + 1, r, x, y, i);
}
bool join(int x, int y)
{
    int z = 1;
    while (fa[x] != x)
    {
        z ^= d[x];
        x = fa[x];
    }
    while (fa[y] != y)
    {
        z ^= d[y];
        y = fa[y];
    }
    if (x == y)
        return !z;
    if (sz[x] > sz[y])
        swap(x, y);
    st[++top] = x;
    fa[x] = y;
    d[x] = z;
    sz[y] += sz[x];
    return 1;
}
void dfs(int p, int l, int r)
{
    int k = top;
    bool ok = 1;
    for (int i : v[p])
        if (!join(a[i], b[i]))
        {
            ok = 0;
            break;
        }
    if (!ok)
    {
        for (int i = l; i <= r; ++i)
            puts("0");
    }
    else if (l == r)
        cout << pw[n - top] << '\n';
    else
    {
        int mid = (l + r) / 2;
        dfs(p * 2, l, mid);
        dfs(p * 2 + 1, mid + 1, r);
    }
    while (top > k)
    {
        int x = st[top--];
        sz[fa[x]] -= sz[x];
        fa[x] = x;
        d[x] = 0;
    }
}
int main()
{
    cin >> n >> m >> q;
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
        pw[i] = pw[i - 1] * 2 % mod;
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> a[i] >> b[i] >> l >> r;
        add(1, 1, q, l, r, i);
    }
    dfs(1, 1, q);
}
