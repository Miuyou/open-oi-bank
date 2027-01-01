#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], port[N], one, many;
int w[N], id[N], best[N], a[N];
bool used[N];
void dfs(int x, int k)
{
    id[x] = k;
    if (!best[k] || w[x] < w[best[k]])
        best[k] = x;
    for (int y : v[x])
    {
        if (!id[y])
            dfs(y, k);
    }
}
bool cmp(int x, int y)
{
    return w[x] < w[y];
}
int take(int k)
{
    int x = port[k].back();
    port[k].pop_back();
    return x;
}
int main()
{
    int n, m, k = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!id[i])
            dfs(i, ++k);
    }
    if (k == 1)
    {
        cout << "0 0";
        return 0;
    }
    if (n < 2 * (k - 1))
    {
        cout << "NO";
        return 0;
    }
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
    {
        used[best[i]] = true;
        port[i].push_back(best[i]);
        ans += w[best[i]];
    }
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!used[i])
            a[++cnt] = i;
    }
    sort(a + 1, a + cnt + 1, cmp);
    for (int i = 1; i <= k - 2; ++i)
    {
        port[id[a[i]]].push_back(a[i]);
        ans += w[a[i]];
    }
    printf("%lld %d\n", ans, k - 1);
    for (int i = 1; i <= k; ++i)
    {
        if (port[i].size() == 1)
            one.push_back(i);
        else
            many.push_back(i);
    }
    while (!many.empty())
    {
        int x = one.back(), y = many.back();
        one.pop_back();
        printf("%d %d\n", take(x), take(y));
        if (port[y].size() == 1)
        {
            many.pop_back();
            one.push_back(y);
        }
    }
    printf("%d %d\n", take(one[0]), take(one[1]));
}
