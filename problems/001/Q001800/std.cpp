#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
pair<long long, long long> a[N];
int main()
{
    long long m, k;
    int n;
    cin >> m >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &a[i].first, &a[i].second);
    sort(a + 1, a + n + 1);
    int t = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r] = a[i];
        if (!t || l > a[t].second + 1)
            a[++t] = a[i];
        else
            a[t].second = max(a[t].second, r);
    }
    int l = 1;
    long long sum = 0, ans = 0;
    for (int r = 1; r <= t; ++r)
    {
        sum += a[r].second - a[r].first + 1;
        while (a[r].second - a[l].first + 1 - sum > k)
        {
            sum -= a[l].second - a[l].first + 1;
            l++;
        }
        ans = max(ans, sum);
    }
    cout << min(m, ans + k);
}
