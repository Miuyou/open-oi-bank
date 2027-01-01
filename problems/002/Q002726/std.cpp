#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], q[N];
int a[N], d[N], k[N], ans[N], path[N], A = 1, B = 1, len;
void dfs(int x, int p)
{
    a[x] = x;
    for (int y : v[x])
    {
        if (y == p)
            continue;
        dfs(y, x);
        if (d[x] + 1 + d[y] > len)
        {
            len = d[x] + 1 + d[y];
            A = a[x];
            B = a[y];
        }
        if (d[y] + 1 > d[x])
        {
            d[x] = d[y] + 1;
            a[x] = a[y];
        }
    }
}
void work(int x, int p, int dep)
{
    path[dep] = x;
    for (int i : q[x])
    {
        if (dep >= k[i])
            ans[i] = path[dep - k[i]];
    }
    for (int y : v[x])
        if (y != p)
            work(y, x, dep + 1);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d%d", &x, &k[i]);
        q[x].push_back(i);
        ans[i] = -1;
    }
    dfs(1, 0);
    work(A, 0, 0);
    work(B, 0, 0);
    for (int i = 1; i <= m; ++i)
        printf("%d\n", ans[i]);
}
