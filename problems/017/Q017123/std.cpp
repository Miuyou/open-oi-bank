#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
long long f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        f[i] = f[i - 1] + b[i];
        if (i >= 2)
            f[i] = min(f[i], f[i - 2] + abs(a[i] - a[i - 1]));
    }
    for (int i = n; i >= 1; --i)
    {
        g[i] = g[i + 1] + b[i];
        if (i < n)
            g[i] = min(g[i], g[i + 2] + abs(a[i] - a[i + 1]));
    }
    long long ans = 1LL << 60;
    while (m--)
    {
        int l, r, c;
        cin >> l >> r >> c;
        long long v = f[l - 1] + g[r + 1];
        if (l > 1 && r < n)
            v = min(v, f[l - 2] + g[r + 2] + abs(a[l - 1] - a[r + 1]));
        ans = min(ans, v + c);
    }
    cout << ans;
}
