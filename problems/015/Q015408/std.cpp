#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], son[N][2], fa[N], l[N], r[N], tot, b[N], bad[N];
void dfs(int x)
{
    if (!x)
        return;
    l[x] = tot + 1;
    dfs(son[x][0]);
    b[++tot] = a[x];
    dfs(son[x][1]);
    r[x] = tot;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int &y : son[i])
        {
            cin >> y;
            if (y)
                fa[y] = i;
        }
    }
    int root = 1;
    while (fa[root])
        root = fa[root];
    dfs(root);
    b[n + 1] = m + 1;
    int cnt = 0;
    for (int i = 1; i < n; ++i)
    {
        bad[i] = b[i] >= b[i + 1];
        cnt += bad[i];
    }
    for (int x = 1; x <= n; ++x)
    {
        int i = l[x], j = r[x], ans = 0;
        if (cnt == bad[i - 1] + bad[j])
        {
            int low = b[i - 1] + 1 - b[i], high = b[j + 1] - 1 - b[j];
            ans = max(0, high - low + 1);
        }
        if (x > 1)
            cout << " ";
        cout << ans;
    }
}
