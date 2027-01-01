#include <bits/stdc++.h>
using namespace std;
pair<int, int> a[200010];
int main()
{
    int n, k, m = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        if (l + k - 1 <= r)
        {
            a[++m] = {l, 1};
            a[++m] = {r - k + 2, -1};
        }
    }
    sort(a + 1, a + m + 1);
    long long c = 0, cnt = 0, sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        sum += c * (c - 1) / 2 * (a[i].first - a[i - 1].first);
        if (a[i].second == 1)
            cnt += c;
        c += a[i].second;
    }
    cout << cnt << " " << sum;
}
