#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int x[N], y[N], c[N], ed[N], fa[N], d[N], sz[N], st[N], top, bad;
long long f[N][2], ans;
vector<int> e[N * 4];
void put(int u, int l, int r, int a, int b, int i)
{
    if (a <= l && r <= b)
    {
        e[u].push_back(i);
        return;
    }
    int m = (l + r) / 2;
    if (a <= m)
        put(u * 2, l, m, a, b, i);
    if (b > m)
        put(u * 2 + 1, m + 1, r, a, b, i);
}
int find(int u, int &v)
{
    while (fa[u] != u)
    {
        v ^= d[u];
        u = fa[u];
    }
    return u;
}
long long best(int u)
{
    return max(f[u][0], f[u][1]);
}
void add(int i)
{
    int t = c[i];
    int a = find(x[i], t);
    int b = find(y[i], t);
    if (a == b)
    {
        bad += t;
        return;
    }
    if (sz[a] < sz[b])
        swap(a, b);
    ans -= best(a) + best(b);
    st[++top] = b;
    fa[b] = a;
    sz[a] += sz[b];
    d[b] = t;
    for (int j = 0; j < 2; ++j)
        f[a][j] += f[b][j ^ t];
    ans += best(a);
}
void undo()
{
    int b = st[top--], a = fa[b];
    for (int j = 0; j < 2; ++j)
        f[a][j] -= f[b][j ^ d[b]];
    sz[a] -= sz[b];
    fa[b] = b;
    d[b] = 0;
}
void dfs(int u, int l, int r)
{
    int old = top, cnt = bad;
    long long s = ans;
    for (int i : e[u])
        add(i);
    if (l == r)
        cout << (bad ? -1 : ans) << "\n";
    else
    {
        int m = (l + r) / 2;
        dfs(u * 2, l, m);
        dfs(u * 2 + 1, m + 1, r);
    }
    while (top > old)
        undo();
    bad = cnt;
    ans = s;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
        cin >> f[i][1];
        ans += f[i][1];
    }
    for (int i = 1; i <= q; ++i)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            cin >> x[i] >> y[i] >> c[i];
            ed[i] = q;
        }
        else
        {
            int j;
            cin >> j;
            ed[j] = i - 1;
        }
    }
    for (int i = 1; i <= q; ++i)
        if (ed[i])
            put(1, 1, q, i, ed[i], i);
    dfs(1, 1, q);
}
