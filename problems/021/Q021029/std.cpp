#include <bits/stdc++.h>
using namespace std;
int n, m, a[10], c[10], ans;
void dfs(int i)
{
    if (i > n)
    {
        ++ans;
        return;
    }
    for (int l = 1; l + a[i] - 1 <= m; ++l)
    {
        for (int j = l; j < l + a[i]; ++j)
            --c[j];
        bool ok = true;
        for (int j = 1; j <= m; ++j)
            if (c[j] < 0 || c[j] > n - i)
                ok = false;
        if (ok)
            dfs(i + 1);
        for (int j = l; j < l + a[i]; ++j)
            ++c[j];
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> c[j];
    dfs(1);
    cout << ans;
}
