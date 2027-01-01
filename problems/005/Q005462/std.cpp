#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
long long a[N], d[N], ans[N];
void dfs(int x, int p, int h)
{
    ans[1] += a[x] * h * h;
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x, h + 1);
            a[x] += a[y];
            d[x] += d[y] + a[y];
        }
}
void work(int x, int p, long long sum)
{
    for (int y : v[x])
        if (y != p)
        {
            ans[y] = ans[x] + 2 * sum - 4 * (d[y] + a[y]) + a[1];
            work(y, x, sum + a[1] - 2 * a[y]);
        }
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0, 0);
    work(1, 0, d[1]);
    for (int i = 1; i <= n; ++i)
        printf("%lld ", ans[i]);
}
