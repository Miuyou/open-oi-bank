#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
vector<int> v[N];
int dfn[N], low[N], tim, part[N];
void dfs(int x, int fa)
{
    dfn[x] = low[x] = ++tim;
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        if (!dfn[y])
        {
            dfs(y, x);
            low[x] = min(low[x], low[y]);
            if (low[y] >= dfn[x])
                part[x]++;
        }
        else
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k, x = n + i;
        scanf("%d", &k);
        while (k--)
        {
            int y;
            scanf("%d", &y);
            v[x].push_back(y);
            v[y].push_back(x);
        }
    }
    dfs(1, 0);
    for (int i = 1; i <= m; ++i)
        printf("%d%c", part[n + i] + 1, i == m ? '\n' : ' ');
}
