#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N], p[N], q[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1, greater<int>());
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] + b[i] < l || a[i] + b[i] > r)
        {
            cout << 0 << "\n";
            return 0;
        }
    }
    p[1] = 1;
    for (int i = 2; i <= n; ++i)
        p[i] = a[i - 1] + b[i] < l ? i : p[i - 1];
    q[n] = n;
    for (int i = n - 1; i >= 1; --i)
        q[i] = a[i + 1] + b[i] > r ? i : q[i + 1];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(b + 1, b + n + 1, r - a[i], greater<int>()) - b;
        int y = upper_bound(b + 1, b + n + 1, l - a[i], greater<int>()) - b - 1;
        ans += max(0, min(q[i], y) - max(p[i], x) + 1);
    }
    cout << ans << "\n";
}
