#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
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
void ban(int x, int y)
{
    v[x].push_back(y ^ 1);
    v[y].push_back(x ^ 1);
}
bool solve(int n)
{
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[2 * i] == id[2 * i + 1])
            return false;
    }
    return true;
}
int value(int x)
{
    return id[2 * x + 1] < id[2 * x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int x, y, u, w;
        scanf("%d%d%d%d", &x, &y, &u, &w);
        if (x == u && y == w)
            continue;
        int a = 2 * x + (y < w), b = 2 * (n + w) + (x < u);
        int c = 2 * (n + y) + (x < u), d = 2 * u + (y < w);
        if (x == u)
            ban(a ^ 1, a ^ 1);
        else if (y == w)
            ban(c ^ 1, c ^ 1);
        else
        {
            ban(a ^ 1, c ^ 1);
            ban(a ^ 1, d ^ 1);
            ban(b ^ 1, c ^ 1);
            ban(b ^ 1, d ^ 1);
        }
    }
    if (!solve(n + m))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        putchar("LR"[value(i)]);
    puts("");
    for (int i = 1; i <= m; ++i)
        putchar("UD"[value(n + i)]);
}
