#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
int a[N], f[N], g[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = 1;
        for (int j = 1; j < i; ++j)
            if (l <= a[i] - a[j] && a[i] - a[j] <= r)
                f[i] = max(f[i], f[j] + 1);
    }
    int ans = 0, cnt = 0;
    for (int i = n; i >= 1; --i)
    {
        g[i] = 1;
        for (int j = i + 1; j <= n; ++j)
            if (l <= a[i] - a[j] && a[i] - a[j] <= r)
                g[i] = max(g[i], g[j] + 1);
        int t = 2 * min(f[i], g[i]) - 1;
        if (t > ans)
            ans = t, cnt = 1;
        else if (t == ans)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
