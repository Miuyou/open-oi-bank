#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, fa[18][N], dep[N], st[N], ed[N], tot;
vector<int> v[N];
void dfs(int x, int f)
{
    dep[x] = dep[f] + 1;
    fa[0][x] = f;
    st[x] = ++tot;
    for (int i = 1; i < 18; ++i)
        fa[i][x] = fa[i - 1][fa[i - 1][x]];
    for (int y : v[x])
        if (y != f)
            dfs(y, x);
    ed[x] = tot;
}
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
}
int jump(int x, int k)
{
    for (int i = 0; i < 18; ++i)
        if (k >> i & 1)
            x = fa[i][x];
    return x;
}

int a[N];
int main()
{
    scanf("%d%d", &n, &q);
    read();
    while (q--)
    {
        int k, y = 1;
        scanf("%d", &k);
        for (int i = 1; i <= k; ++i)
        {
            int x, b;
            scanf("%d%d", &x, &b);
            a[i] = jump(x, min(b, dep[x] - 1));
            if (dep[a[i]] > dep[y])
                y = a[i];
        }
        int ans = dep[y] - 1;
        for (int i = 1; i <= k; ++i)
            if (st[y] < st[a[i]] || st[y] > ed[a[i]])
                ans = -1;
        printf("%d\n", ans);
    }
}
