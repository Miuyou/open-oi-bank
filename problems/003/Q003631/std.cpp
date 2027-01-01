#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, fa[N], d[N], sz[N], son[N], top[N];
vector<int> v[N];
void dfs(int x)
{
    d[x] = d[fa[x]] + 1;
    sz[x] = 1;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]] || (sz[y] == sz[son[x]] && y < son[x]))
            son[x] = y;
    }
}
void split(int x, int h)
{
    top[x] = h;
    if (son[x])
        split(son[x], h);
    for (int y : v[x])
    {
        if (y != son[x])
            split(y, y);
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i]);
        v[fa[i]].push_back(i);
    }
    dfs(1);
    split(1, 1);
    while (q--)
    {
        int x, y, ans = 0;
        scanf("%d%d", &x, &y);
        while (top[x] != top[y])
        {
            if (d[top[x]] < d[top[y]])
                swap(x, y);
            x = fa[top[x]];
            ans++;
        }
        printf("%d\n", ans);
    }
}
