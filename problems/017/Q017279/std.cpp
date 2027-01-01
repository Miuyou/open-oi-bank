#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int c[N], a[N], pre[41], f[N][41];
long long s[N], ans[N];
vector<int> v[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int x = n; x >= 1; --x)
    {
        int u = pre[c[x]];
        if (u)
            v[x].push_back(u);
        s[x] = a[x] + s[u];
        pre[c[x]] = x;
        fill(f[x] + 1, f[x] + k + 1, n + 1);
        f[x][c[x]] = x;
        for (int y : v[x])
        {
            for (int j = 1; j <= k; ++j)
                f[x][j] = min(f[x][j], f[y][j]);
        }
        for (int j = 1; j <= k; ++j)
            ans[x] += s[f[x][j]];
    }
    for (int x = 1; x <= n; ++x)
        cout << ans[x] << " ";
}
