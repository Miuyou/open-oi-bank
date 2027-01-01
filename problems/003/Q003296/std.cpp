#include <bits/stdc++.h>
using namespace std;
const int N = 6010;
long long a[N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    for (int len = 1; len < n; ++len)
    {
        for (int l = 1; l + len - 1 <= 2 * n; ++l)
            f[l] = max(a[l] - f[l + 1], a[l + len - 1] - f[l]);
    }
    long long ans = -(1LL << 60);
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long d = a[i] - f[i + 1];
        ans = max(ans, d);
        if (d > 0)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
