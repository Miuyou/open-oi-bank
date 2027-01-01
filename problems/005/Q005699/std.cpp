#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, tot, dfn[N], ed[N], dep[N], fa[N][19];
vector<int> v[N];
void dfs(int x, int f)
{
    dfn[x] = ++tot;
    fa[x][0] = f;
    dep[x] = dep[f] + 1;
    for (int i = 1; i <= 18; ++i)
        fa[x][i] = fa[fa[x][i - 1]][i - 1];
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
    ed[x] = tot;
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
}
bool cmp(int x, int y)
{
    return dfn[x] < dfn[y];
}
bool anc(int x, int y)
{
    return dfn[x] <= dfn[y] && ed[x] >= dfn[y];
}
int lca(int x, int y)
{
    if (anc(x, y))
        return x;
    for (int i = 18; i >= 0; --i)
        if (fa[x][i] && !anc(fa[x][i], y))
            x = fa[x][i];
    return fa[x][0];
}
int a[N * 2], st[N], top, pre[N];
void build(int &k)
{
    a[++k] = 1;
    sort(a + 1, a + k + 1, cmp);
    int len = k;
    for (int i = 2; i <= len; ++i)
        a[++k] = lca(a[i - 1], a[i]);
    sort(a + 1, a + k + 1, cmp);
    k = unique(a + 1, a + k + 1) - a - 1;
    top = 0;
    for (int i = 1; i <= k; ++i)
    {
        int x = a[i];
        while (top && !anc(st[top], x))
            --top;
        pre[x] = st[top];
        st[++top] = x;
    }
}

int d[N], cnt[N];
int main()
{
    init();
    while (q--)
    {
        int k;
        scanf("%d", &k);
        for (int i = 1; i <= k; ++i)
        {
            scanf("%d", &a[i]);
            cnt[a[i]] = 1;
            d[a[i]] = 0;
        }
        build(k);
        int best = n + 1;
        long long ans = 0;
        for (int i = k; i > 1; --i)
        {
            int x = a[i], y = pre[x], z = d[x] + dep[x] - dep[y];
            if (cnt[y])
            {
                if (z + d[y] < best)
                {
                    best = z + d[y];
                    ans = 0;
                }
                if (z + d[y] == best)
                    ans += 1LL * cnt[x] * cnt[y];
            }
            if (!cnt[y] || d[y] > z)
            {
                d[y] = z;
                cnt[y] = 0;
            }
            if (d[y] == z)
                cnt[y] += cnt[x];
            cnt[x] = 0;
        }
        cnt[1] = 0;
        printf("%d %lld\n", best, ans);
    }
}
