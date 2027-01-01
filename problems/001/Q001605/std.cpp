#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N], b[N];
int main()
{
    int n, m = 0, k = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, t;
        scanf("%d%d%d", &l, &r, &t);
        if (t)
            a[++m] = {l, r};
        else
            b[++k] = {r, l};
    }
    sort(a + 1, a + m + 1);
    for (int i = 2; i <= m; ++i)
        if (a[i - 1].second > a[i].first)
        {
            cout << -1;
            return 0;
        }
    sort(b + 1, b + k + 1);
    int ans = m, last = 0;
    for (int i = 1; i <= k; ++i)
    {
        auto [r, l] = b[i];
        if (l < last)
            continue;
        int p = lower_bound(a + 1, a + m + 1, make_pair(l, 0)) - a;
        if (p <= m && a[p].first < r)
            continue;
        if (p > 1 && a[p - 1].second > l)
            continue;
        last = r;
        ++ans;
    }
    cout << ans;
}
