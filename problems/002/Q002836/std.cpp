#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int a[N][N], d[N], pre[N];
bool vis[N];
bool check(int s, int x, int fa, int w)
{
    if (x != s && a[s][x] != w)
        return false;
    for (auto e : v[x])
    {
        if (e.y != fa && !check(s, e.y, x, min(w, e.w)))
            return false;
    }
    return true;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &a[i][j]);
    }
    d[1] = INT_MAX;
    for (int i = 1; i <= n; ++i)
    {
        int x = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!x || d[j] > d[x]))
                x = j;
        }
        vis[x] = true;
        if (pre[x])
        {
            v[x].push_back({pre[x], d[x]});
            v[pre[x]].push_back({x, d[x]});
        }
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && a[x][j] > d[j])
            {
                d[j] = a[x][j];
                pre[j] = x;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!check(i, i, 0, INT_MAX))
        {
            puts("NO");
            return 0;
        }
    }
    puts("YES");
    for (int i = 2; i <= n; ++i)
        printf("%d %d %d\n", i, pre[i], d[i]);
}
