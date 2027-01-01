#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
struct edge
{
    int y, id;
};
vector<edge> v[N];
int p[N], ans[M], cnt;
bool used[M];
void dfs(int x)
{
    while (p[x] < (int)v[x].size())
    {
        edge e = v[x][p[x]++];
        int i = abs(e.id);
        if (used[i])
            continue;
        used[i] = 1;
        dfs(e.y);
        ans[++cnt] = e.id;
    }
}
int main()
{
    int n, m, s, k = 0;
    cin >> n >> m >> s;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, -i});
    }
    for (int i = 1; i <= n; ++i)
        k += v[i].size() % 2;
    if (k && !(k == 2 && v[s].size() % 2))
    {
        puts("NO");
        return 0;
    }
    dfs(s);
    if (cnt < m)
    {
        puts("NO");
        return 0;
    }
    for (int i = m; i; --i)
        printf("%d%c", ans[i], i == 1 ? '\n' : ' ');
}
