#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], f[N], g[N], q[N];
int main()
{
    int n, k, l = 1, r = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = min(a[i], f[i - 1] + 1);
    }
    for (int i = n; i >= 1; --i)
        g[i] = min(a[i], g[i + 1] + 1);
    long long ans = 0;
    for (int j = 1; j <= n; ++j)
    {
        int i = j - k + 1;
        while (l <= r && a[q[r]] >= a[j])
            --r;
        q[++r] = j;
        if (q[l] < i)
            ++l;
        if (i >= 1)
            ans += min({a[q[l]], f[i - 1] + 1, g[j + 1] + 1});
    }
    cout << ans;
}
