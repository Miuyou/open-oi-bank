#include <bits/stdc++.h>
using namespace std;
int n, m;
pair<int, int> a[5010], b[5010];
int work(int l, int r)
{
    int ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        auto [y, x] = a[i];
        if (y > r)
            break;
        if (x >= l)
        {
            ++ans;
            l = y;
        }
    }
    return ans;
}
int main()
{
    int t, k = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        if (l < r)
            a[++m] = {r, l};
        else
            b[++k] = {r, l};
    }
    sort(a + 1, a + m + 1);
    int ans = work(0, t);
    for (int i = 1; i <= k; ++i)
        ans = max(ans, 1 + work(b[i].first, b[i].second));
    cout << ans;
}
