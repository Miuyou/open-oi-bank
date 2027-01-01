#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
string a[N];
int d[N], pre[N];
bool vis[N];
int main()
{
    int n, l, ans = 0;
    cin >> n >> l;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    fill(d + 1, d + n + 1, -1);
    d[1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!u || d[j] > d[u]))
                u = j;
        }
        ans += d[u];
        vis[u] = true;
        for (int j = 1; j <= n; ++j)
        {
            if (vis[j])
                continue;
            int w = 0;
            for (int k = 0; k < l; ++k)
                w += (a[u][k] != a[j][k]);
            if (w > d[j])
            {
                d[j] = w;
                pre[j] = u;
            }
        }
    }
    cout << ans << "\n";
    for (int i = 2; i <= n; ++i)
        cout << i << " " << pre[i] << "\n";
}
