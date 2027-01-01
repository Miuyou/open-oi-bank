#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], f[N], g[N];
int main()
{
    int n, k, ans = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = 1;
        if (i > 1 && a[i] > a[i - 1])
            f[i] = f[i - 1] + 1;
        ans = max(ans, f[i]);
    }
    for (int i = n; i >= 2; --i)
    {
        g[i] = 1;
        if (i < n && a[i] < a[i + 1])
            g[i] = g[i + 1] + 1;
        if (a[i - 1] < a[i] + k)
            ans = max(ans, f[i - 1] + g[i]);
    }
    cout << ans;
}
