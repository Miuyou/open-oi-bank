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
vector<int> out[N], in[N];
bool hasout[N], hasin[N], ok[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int y : v[x])
        {
            if (id[x] == id[y])
                continue;
            out[id[x]].push_back(id[y]);
            in[id[y]].push_back(id[x]);
        }
    }
    int k = 0;
    for (int i = cnt; i >= 1; --i)
    {
        k++;
        for (int x : in[i])
        {
            if (hasout[x])
                continue;
            hasout[x] = true;
            k--;
        }
        ok[i] = (k == 1);
    }
    k = 0;
    for (int i = 1; i <= cnt; ++i)
    {
        k++;
        for (int x : out[i])
        {
            if (hasin[x])
                continue;
            hasin[x] = true;
            k--;
        }
        if (k != 1)
            ok[i] = false;
    }
    for (int i = 1; i <= n; ++i)
        putchar(ok[id[i]] ? '1' : '0');
    puts("");
}
