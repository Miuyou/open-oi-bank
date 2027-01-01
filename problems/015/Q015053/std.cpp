#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], f[1000010];
int main()
{
    int n, L, R, m = 0;
    cin >> n >> L >> R;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        ++f[b[i]];
        m = max(m, b[i]);
    }
    for (int i = 1; i <= m; ++i)
        f[i] += f[i - 1];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int l = max(0, L - a[i]), r = min(m, R - a[i]);
        if (l > r)
            continue;
        ans += f[r] - (l ? f[l - 1] : 0);
        if (l <= b[i] && b[i] <= r)
            --ans;
    }
    cout << ans;
}
