#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int son[N][2], fa[N], l[N], r[N], dep[N], h[N], pre[N], suf[N], tot;
void dfs(int x)
{
    l[x] = ++tot;
    pre[tot] = suf[tot] = dep[x];
    for (int y : son[x])
        if (y)
        {
            dep[y] = dep[x] + 1;
            dfs(y);
            h[x] = max(h[x], h[y] + 1);
        }
    r[x] = tot;
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int &v : son[i])
        {
            cin >> v;
            if (v)
                fa[v] = i;
        }
    }
    int root = 1;
    while (fa[root])
        root = fa[root];
    dfs(root);
    for (int i = 1; i <= n; ++i)
        pre[i] = max(pre[i], pre[i - 1]);
    for (int i = n; i; --i)
        suf[i] = max(suf[i], suf[i + 1]);
}
int n, tr[N], node[N], ans[N];
vector<int> layer[N], ask[N];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        tr[x] += v;
}
int sum(int x)
{
    int v = 0;
    for (; x; x -= x & -x)
        v += tr[x];
    return v;
}
int main()
{
    int q;
    cin >> n >> q;
    init(n);
    for (int x = 1; x <= n; ++x)
        layer[dep[x]].push_back(x);
    for (int i = 1; i <= q; ++i)
    {
        int x, k;
        cin >> x >> k;
        if (!fa[x] || max(pre[l[x] - 1], suf[r[x] + 1]) > k)
            continue;
        int t = k - h[x] - 1;
        if (t < 0)
            continue;
        node[i] = x;
        ask[t].push_back(i);
    }
    int total = 0;
    for (int t = 0; t < n; ++t)
    {
        for (int x : layer[t])
        {
            int v = (!son[x][0]) + (!son[x][1]);
            add(l[x], v);
            total += v;
        }
        for (int i : ask[t])
        {
            int x = node[i];
            ans[i] = total - sum(r[x]) + sum(l[x] - 1);
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
