#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ori[N], n, q, tot, fa[N], dep[N], son[N], sz[N], top[N], dfn[N];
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
    ori[tot] = x;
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

int c[N], on[N];
int get(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s;
}
int kth(int k)
{
    int x = 0;
    for (int i = 17; i >= 0; --i)
    {
        int y = x + (1 << i);
        if (y <= n && c[y] < k)
        {
            x = y;
            k -= c[y];
        }
    }
    return ori[x + 1];
}
int main()
{
    init();
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            on[x] ^= 1;
            for (int i = dfn[x]; i <= n; i += i & -i)
                c[i] += on[x] ? 1 : -1;
        }
        else
        {
            int k;
            scanf("%d", &k);
            int ans = -1;
            while (x)
            {
                int r = get(dfn[x]), cnt = r - get(dfn[top[x]] - 1);
                if (k <= cnt)
                {
                    ans = kth(r - k + 1);
                    break;
                }
                k -= cnt;
                x = fa[top[x]];
            }
            printf("%d\n", ans);
        }
    }
}
