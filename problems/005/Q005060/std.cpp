#include <bits/stdc++.h>
using namespace std;
int a[200010], d[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        ++d[l];
        --d[r + 1];
    }
    for (int i = 1; i <= n; ++i)
        d[i] += d[i - 1];
    sort(a + 1, a + n + 1);
    sort(d + 1, d + n + 1);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += 1LL * a[i] * d[i];
    cout << ans;
}
