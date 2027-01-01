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
int a[M], b[M], num[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, l, r, f;
        scanf("%d%d%d%d%d", &x, &y, &l, &r, &f);
        if (f < r)
            v[x].push_back(y);
        if (f > l)
            v[y].push_back(x);
        if (l < r)
        {
            a[i] = x;
            b[i] = y;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
        ++num[id[i]];
    for (int i = 1; i <= m; ++i)
    {
        if (a[i] && id[a[i]] == id[b[i]])
            --num[id[a[i]]];
    }
    for (int i = 1; i <= cnt; ++i)
    {
        if (num[i] <= 0)
        {
            cout << "YES";
            return 0;
        }
    }
    cout << "NO";
}
