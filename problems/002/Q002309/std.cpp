#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], d[N], r[N], g[N];
int main()
{
    int n, m = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i >= 1; --i)
    {
        int p = lower_bound(d + 1, d + m + 1, a[i]) - d;
        d[p] = a[i];
        m = max(m, p);
        r[i] = p;
    }
    m = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        int p = lower_bound(d + 1, d + m + 1, x) - d;
        d[p] = x;
        m = max(m, p);
        if (g[x])
            ans = max(ans, g[x] + r[i]);
        g[x] = max(p, g[x] + 1);
    }
    cout << ans;
}
