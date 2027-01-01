#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m, a[M], b[M], st[M], top, dfn[N], low[N], tot, mark[N], id;
bool ans[M];
vector<int> v[N];
void pop(int last)
{
    int t = top, cnt = 0;
    ++id;
    while (1)
    {
        int k = st[top--];
        for (int x : {a[k], b[k]})
            if (mark[x] != id)
            {
                mark[x] = id;
                ++cnt;
            }
        if (k == last)
            break;
    }
    if (t - top == cnt)
        for (int i = top + 1; i <= t; ++i)
            ans[st[i]] = 1;
}
void dfs(int x, int fa)
{
    low[x] = dfn[x] = ++tot;
    for (int k : v[x])
    {
        int y = a[k] + b[k] - x;
        if (y == fa)
            continue;
        if (!dfn[y])
        {
            st[++top] = k;
            dfs(y, x);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
                pop(k);
        }
        else if (dfn[y] < dfn[x])
        {
            st[++top] = k;
            low[x] = min(low[x], dfn[y]);
        }
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> a[i] >> b[i];
        v[a[i]].push_back(i);
        v[b[i]].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i, 0);
    for (int i = 1; i <= m; ++i)
        printf("%d ", ans[i]);
}
