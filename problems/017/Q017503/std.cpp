#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
vector<int> e[N];
int n, a[N], p[N], sz[N], d[N], son[N], top[N], dfn[N], id[N], tot;
int s[N], tr[N * 4];
bool tag[N * 4];
void dfs(int x, int h)
{
    top[x] = h;
    dfn[x] = ++tot;
    id[tot] = x;
    if (son[x])
        dfs(son[x], h);
    for (int y : e[x])
        if (y != son[x])
            dfs(y, y);
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        tr[u] = s[id[l]];
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    tr[u] = tr[u * 2] + tr[u * 2 + 1];
}
void rev(int u, int len)
{
    tr[u] = len - tr[u];
    tag[u] ^= 1;
}
void change(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        rev(u, r - l + 1);
        return;
    }
    int m = (l + r) / 2;
    if (tag[u])
    {
        rev(u * 2, m - l + 1);
        rev(u * 2 + 1, r - m);
        tag[u] = 0;
    }
    if (x <= m)
        change(u * 2, l, m, x, y);
    if (y > m)
        change(u * 2 + 1, m + 1, r, x, y);
    tr[u] = tr[u * 2] + tr[u * 2 + 1];
}
void path(int x, int y)
{
    while (top[x] != top[y])
    {
        if (d[top[x]] < d[top[y]])
            swap(x, y);
        change(1, 1, n, dfn[top[x]], dfn[x]);
        x = p[top[x]];
    }
    if (d[x] > d[y])
        swap(x, y);
    if (x != y)
        change(1, 1, n, dfn[x] + 1, dfn[y]);
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i] >> a[i];
        if (p[i])
            e[p[i]].push_back(i);
        d[i] = d[p[i]] + 1;
        s[i] = a[i];
        sz[i] = 1;
    }
    for (int i = n; i > 1; --i)
    {
        int x = p[i];
        s[x] ^= s[i];
        sz[x] += sz[i];
        if (sz[i] > sz[son[x]])
            son[x] = i;
    }
    dfs(1, 1);
    build(1, 1, n);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        if (a[x] != a[y])
        {
            path(x, y);
            swap(a[x], a[y]);
        }
        cout << tr[1] << "\n";
    }
}
