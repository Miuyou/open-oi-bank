#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], pre[N], ans[N];
void dfs(int x, int fa)
{
    ans[x] = pre[a[x]];
    pre[a[x]] = x;
    for (auto y : v[x])
        if (y != fa)
            dfs(y, x);
    pre[a[x]] = ans[x];
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(s, 0);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
