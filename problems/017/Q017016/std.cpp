#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], l[N], r[N], x[N], y[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
        x[i] = i > 1 && a[i - 1] < a[i] ? x[i - 1] + 1 : 1;
    for (int i = n; i >= 1; --i)
        y[i] = i < n && a[i] < a[i + 1] ? y[i + 1] + 1 : 1;
    for (int i = 1; i <= n; ++i)
    {
        int ans = 1;
        if (i > 1 && r[i] > a[i - 1])
            ans = max(ans, x[i - 1] + 1);
        if (i < n && l[i] < a[i + 1])
            ans = max(ans, y[i + 1] + 1);
        if (i > 1 && i < n && max(l[i], a[i - 1] + 1) <= min(r[i], a[i + 1] - 1))
            ans = x[i - 1] + y[i + 1] + 1;
        cout << ans << " ";
    }
}
