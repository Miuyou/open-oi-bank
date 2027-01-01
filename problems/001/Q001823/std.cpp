#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int st[N], now[N], dfn[N], tot;
bool done[N];
char ans[M];
int main()
{
    int n, m, top = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (dfn[i])
            continue;
        st[++top] = i;
        dfn[i] = ++tot;
        while (top)
        {
            int x = st[top];
            if (now[x] == (int)v[x].size())
            {
                done[x] = 1;
                top--;
                continue;
            }
            edge e = v[x][now[x]++];
            int y = e.y;
            if (!dfn[y])
            {
                ans[e.id] = 'T';
                st[++top] = y;
                dfn[y] = ++tot;
            }
            else if (!done[y])
                ans[e.id] = 'B';
            else if (dfn[y] > dfn[x])
                ans[e.id] = 'F';
            else
                ans[e.id] = 'X';
        }
    }
    puts(ans + 1);
}
