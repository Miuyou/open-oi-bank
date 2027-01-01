#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], d[N], f[N], v[N];
void dfs(int p)
{
    if (!p)
        return;
    if (l[p])
        f[l[p]] = p;
    if (r[p])
        f[r[p]] = p;
    dfs(l[p]);
    dfs(r[p]);
    d[p] = d[r[p]] + 1;
}
void up(int x)
{
    if (d[l[x]] < d[r[x]])
        swap(l[x], r[x]);
    d[x] = d[r[x]] + 1;
}
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (v[x] > v[y] || (v[x] == v[y] && x > y))
        swap(x, y);
    r[x] = meld(r[x], y);
    f[r[x]] = x;
    up(x);
    return x;
}
int main()
{
    int n, q, root;
    cin >> n >> q >> root;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &v[i], &l[i], &r[i]);
    dfs(root);
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int y = meld(l[x], r[x]), p = f[x], cnt = 0;
        if (y)
            f[y] = p;
        if (!p)
            root = y;
        else if (l[p] == x)
            l[p] = y;
        else
            r[p] = y;
        while (p)
        {
            int old = d[p];
            up(p);
            if (old == d[p])
                break;
            cnt++;
            p = f[p];
        }
        printf("%d %d %d\n", root, d[root], cnt);
    }
}
