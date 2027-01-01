#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], a[N], mn[N], mx[N], ans;
bool dfs(int x)
{
    if (!l[x])
    {
        mn[x] = mx[x] = a[x];
        return 1;
    }
    int u = l[x], v = r[x];
    if (!dfs(u) || !dfs(v))
        return 0;
    if (mx[v] < mn[u])
        ans++;
    else if (mx[u] > mn[v])
        return 0;
    mn[x] = min(mn[u], mn[v]);
    mx[x] = max(mx[u], mx[v]);
    return 1;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &l[i], &r[i], &a[i]);
    cout << (dfs(1) ? ans : -1);
}
