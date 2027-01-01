#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int fa[N], nxt[N], que[N], ans[N * 2], cnt;
void dfs(int x)
{
    ans[++cnt] = x;
    for (auto y : v[x])
    {
        if (fa[y] != x || y == nxt[x])
            continue;
        dfs(y);
        ans[++cnt] = x;
    }
    if (nxt[x])
        dfs(nxt[x]);
}
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    int l = 0, r = 1;
    que[0] = 1;
    fa[1] = -1;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            if (fa[y])
                continue;
            fa[y] = x;
            que[r++] = y;
        }
    }
    for (int x = t; x != 1; x = fa[x])
        nxt[fa[x]] = x;
    dfs(1);
    printf("%d\n", cnt - 1);
    for (int i = 1; i <= cnt; ++i)
        printf("%d%c", ans[i], i == cnt ? '\n' : ' ');
}
