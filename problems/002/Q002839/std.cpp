#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
const int M = 300000 + 10;
int a[M], b[M], w[M], ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i], &b[i], &w[i]);
        v[a[i]].push_back(b[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x = a[i];
        if (id[x] != id[b[i]])
            continue;
        if (!ans[x] || w[i] < w[ans[x]])
            ans[x] = i;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
