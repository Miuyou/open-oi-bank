#include <bits/stdc++.h>
using namespace std;
const int N = 600010;
int n, tot, cnt, top, dfn[N], low[N], st[N], col[N];
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!col[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x])
    {
        ++cnt;
        while (1)
        {
            int y = st[top--];
            col[y] = cnt;
            if (y == x)
                break;
        }
    }
}

void imply(int x, int y)
{
    v[x].push_back(y);
    v[y ^ 1].push_back(x ^ 1);
}
int main()
{
    int m, k;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        imply(2 * x + 1, 2 * y);
    }
    while (k--)
    {
        int c, last = 0;
        scanf("%d", &c);
        while (c--)
        {
            int x;
            scanf("%d", &x);
            x *= 2;
            int y = 2 * (++n);
            imply(x, y);
            if (last)
            {
                imply(last, y);
                imply(x, last ^ 1);
            }
            last = y;
        }
    }
    for (int i = 2; i <= n * 2 + 1; ++i)
        if (!dfn[i])
            dfs(i);
    for (int i = 1; i <= n; ++i)
        if (col[2 * i] == col[2 * i + 1])
        {
            puts("No");
            return 0;
        }
    puts("Yes");
}
