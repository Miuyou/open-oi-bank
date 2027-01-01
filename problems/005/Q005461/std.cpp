#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w;
};
vector<edge> v[N];
long long d[N], sum;
void dfs(int x, int p)
{
    for (auto [y, w] : v[x])
        if (y != p)
        {
            if (w < 0)
                sum -= w;
            d[y] = d[x] + w;
            dfs(y, x);
        }
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w});
        v[y].push_back({x, -w});
    }
    dfs(1, 0);
    for (int i = 1; i <= n; ++i)
        printf("%lld ", sum + d[i]);
}
