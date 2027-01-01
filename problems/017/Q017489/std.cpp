#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], l[N], r[N], f[N], g[N];
bool ok(int i)
{
    int d = a[i + 1] - a[i];
    return l[i] <= d && d <= r[i];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
        cin >> l[i] >> r[i];
    f[1] = g[n] = 1;
    for (int i = 2; i <= n; ++i)
        f[i] = ok(i - 1) ? f[i - 1] + 1 : 1;
    for (int i = n - 1; i >= 1; --i)
        g[i] = ok(i) ? g[i + 1] + 1 : 1;
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        ans = max(ans, f[i]);
        ans = max(ans, 1 + max(f[i - 1], g[i + 1]));
        if (i == 1 || i == n)
            continue;
        int x = max(a[i - 1] + l[i - 1], a[i + 1] - r[i]);
        int y = min(a[i - 1] + r[i - 1], a[i + 1] - l[i]);
        if (x <= y)
            ans = max(ans, f[i - 1] + 1 + g[i + 1]);
    }
    cout << ans;
}
