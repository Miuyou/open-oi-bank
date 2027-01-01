#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], cnt[N], mn[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        a[i] = b[i] = x % m;
    }
    sort(b + 1, b + n + 1);
    int k = unique(b + 1, b + n + 1) - b - 1;
    fill(mn + 1, mn + k + 1, n + 1);
    long long ans = 0;
    int u = 0, v = 0;
    for (int i = n; i >= 1; --i)
    {
        int p = b + k + 1 - lower_bound(b + 1, b + k + 1, m - a[i]), t = n + 1;
        for (int j = p; j; j -= j & -j)
        {
            ans += cnt[j];
            t = min(t, mn[j]);
        }
        if (t <= n)
        {
            u = i;
            v = t;
        }
        p = b + k + 1 - lower_bound(b + 1, b + k + 1, a[i]);
        for (int j = p; j <= k; j += j & -j)
        {
            cnt[j]++;
            mn[j] = min(mn[j], i);
        }
    }
    cout << ans << " " << u << " " << v;
}
