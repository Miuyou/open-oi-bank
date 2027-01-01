#include <bits/stdc++.h>
using namespace std;
pair<long long, long long> a[200005];
int main()
{
    int n;
    cin >> n;
    long long w = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &a[i].first, &a[i].second);
        w += a[i].second;
    }
    sort(a + 1, a + n + 1);
    long long sum = 0, l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [x, v] = a[i];
        if (2 * sum < w)
            l = x;
        if (2 * sum <= w)
            r = x;
        sum += v;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += a[i].second * abs(l - a[i].first);
    cout << l << " " << r << " " << ans;
}
