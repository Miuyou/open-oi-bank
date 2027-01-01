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
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    while (q--)
    {
        int x, y, b;
        cin >> x >> y >> b;
        if (!fa[x] || son[y][b] || (l[x] <= l[y] && l[y] <= r[x]))
        {
            cout << -1 << "\n";
            continue;
        }
        int outside = max(pre[l[x] - 1], suf[r[x] + 1]);
        cout << max(outside, dep[y] + 1 + h[x]) << "\n";
    }
}
