#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
bool pre[N], suf[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
        cin >> b[i];
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n, greater<int>());
    pre[0] = suf[n + 1] = true;
    for (int i = 1; i < n; ++i)
    {
        int v = a[i] + b[i];
        pre[i] = pre[i - 1] && l <= v && v <= r;
    }
    for (int i = n; i >= 2; --i)
    {
        int v = a[i] + b[i - 1];
        suf[i] = suf[i + 1] && l <= v && v <= r;
    }
    int ans = 0, p = 0;
    for (int i = n; i >= 1; --i)
    {
        if (!pre[i - 1] || !suf[i + 1])
            continue;
        int x = max(p + 1, l - a[i]), y = min(1000000000, r - a[i]);
        if (x <= y)
        {
            ans += y - x + 1;
            p = y;
        }
    }
    cout << ans << "\n";
}
