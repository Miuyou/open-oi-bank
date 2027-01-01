#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int p[N], cnt;
bool used[M];
char ans[M];
void dfs(int x)
{
    while (p[x] < (int)v[x].size())
    {
        edge e = v[x][p[x]++];
        if (used[e.id])
            continue;
        used[e.id] = 1;
        dfs(e.y);
        ans[e.id] = (cnt++ % 2) ? 'B' : 'R';
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    for (int i = 1; i <= n; ++i)
        if (v[i].size() % 2)
        {
            puts("NO");
            return 0;
        }
    for (int i = 1; i <= n; ++i)
    {
        if (p[i] || v[i].empty())
            continue;
        cnt = 0;
        dfs(i);
        if (cnt % 2)
        {
            puts("NO");
            return 0;
        }
    }
    puts(ans + 1);
}
