#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, mod = 1000000007;
const long long INF = 1LL << 60;
struct State
{
    long long cost, ways;
};
State a[N], b[N], c[N];
int w[N];
vector<int> v[N];
State best(State x, State y)
{
    if (x.cost < y.cost)
        return x;
    if (x.cost > y.cost)
        return y;
    return {x.cost, (x.ways + y.ways) % mod};
}
State add(State x, State y)
{
    if (x.cost == INF || y.cost == INF)
        return {INF, 0};
    return {x.cost + y.cost, x.ways * y.ways % mod};
}
void dfs(int x, int fa)
{
    a[x] = {w[x], 1};
    b[x] = {INF, 0};
    c[x] = {0, 1};
    for (int y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        a[x] = add(a[x], best(b[y], c[y]));
        b[x] = best(add(b[x], best(a[y], b[y])), add(c[x], a[y]));
        c[x] = add(c[x], b[y]);
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    State ans = best(a[1], b[1]);
    cout << ans.cost << " " << ans.ways;
}
