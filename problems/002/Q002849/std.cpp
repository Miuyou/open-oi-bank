#include <bits/stdc++.h>
using namespace std;
const int N = 240000 + 10;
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
int main()
{
    int n, m, k, r;
    cin >> n >> m >> k >> r;
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        for (int i = 0; i < k; ++i)
        {
            v[x + i * n].push_back(y + (i + w) % k * n);
        }
    }
    for (int i = 1; i <= n * k; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
        putchar(id[i] == id[i + r * n] ? '1' : '0');
    puts("");
}
