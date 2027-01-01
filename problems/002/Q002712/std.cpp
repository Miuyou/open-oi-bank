#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long a[N], b[N];
int from[N];
void add(int x, int y, long long d)
{
    if (d > a[x])
    {
        b[x] = a[x];
        a[x] = d;
        from[x] = y;
    }
    else
        b[x] = max(b[x], d);
}
void dfs(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        dfs(e.y, x);
        add(x, e.y, a[e.y] + e.w);
    }
}
void work(int x, int fa)
{
    for (auto e : v[x])
    {
        if (e.y == fa)
            continue;
        long long d = from[x] == e.y ? b[x] : a[x];
        add(e.y, x, d + e.w);
        work(e.y, x);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    work(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", a[i] + b[i], i == n ? '\n' : ' ');
}
