#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], p[N], ans[N];
vector<int> v[N];
bool cmp(int x, int y)
{
    if (a[x] != a[y])
        return a[x] > a[y];
    return x < y;
}
void dfs(int x, int z)
{
    ans[x] = z;
    for (int y : v[x])
        if (!ans[y])
            dfs(y, z);
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[y].push_back(x);
    }
    sort(p + 1, p + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
        if (!ans[p[i]])
            dfs(p[i], p[i]);
    for (int i = 1; i <= n; ++i)
        printf("%d ", ans[i]);
}
