#include <bits/stdc++.h>
using namespace std;
int a[1000010], f[1000010], g[1000010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i > 1)
        {
            f[i] = f[i - 1] + (a[i - 1] < a[i]);
            g[i] = g[i - 1] + (a[i - 1] > a[i]);
        }
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        int ans = g[r] - g[l];
        if (l > 1)
            ans += f[l - 1] + (a[l - 1] < a[r]);
        if (r < n)
            ans += f[n] - f[r + 1] + (a[l] < a[r + 1]);
        cout << ans << "\n";
    }
}
