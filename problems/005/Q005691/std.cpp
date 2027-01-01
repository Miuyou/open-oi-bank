#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, tot, fa[N], dep[N], son[N], sz[N], top[N], dfn[N];
vector<int> v[N];
void dfs(int x, int f)
{
    fa[x] = f;
    dep[x] = dep[f] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        if (y == f)
            continue;
        dfs(y, x);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}
void dfs2(int x, int t)
{
    top[x] = t;
    dfn[x] = ++tot;
    if (son[x])
        dfs2(son[x], t);
    for (int y : v[x])
        if (y != fa[x] && y != son[x])
            dfs2(y, y);
}
void init()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    dfs2(1, 1);
}

long long a[N], b[N];
void add(int x, int c)
{
    for (int i = x; i <= n; i += i & -i)
    {
        a[i] += c;
        b[i] += 1LL * x * c;
    }
}
long long sum(int x)
{
    long long ans = 0;
    for (int i = x; i; i -= i & -i)
        ans += a[i] * (x + 1) - b[i];
    return ans;
}
int main()
{
    init();
    while (q--)
    {
        int op, x, y, c;
        scanf("%d%d", &op, &x);
        if (op == 2)
        {
            printf("%lld\n", sum(dfn[x] + sz[x] - 1) - sum(dfn[x] - 1));
            continue;
        }
        scanf("%d%d", &y, &c);
        while (top[x] != top[y])
        {
            if (dep[top[x]] < dep[top[y]])
                swap(x, y);
            add(dfn[top[x]], c);
            add(dfn[x] + 1, -c);
            x = fa[top[x]];
        }
        if (dep[x] > dep[y])
            swap(x, y);
        add(dfn[x], c);
        add(dfn[y] + 1, -c);
    }
}
