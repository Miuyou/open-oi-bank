#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
long long l[N], r[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 2; i <= n; i += 2)
        l[i] = l[i - 2] + a[i].first - a[i - 1].first;
    for (int i = n - 1; i >= 1; i -= 2)
        r[i] = r[i + 2] + a[i + 1].first - a[i].first;
    pair<long long, int> ans = {LLONG_MAX, 0};
    for (int i = 1; i <= n; ++i)
    {
        long long t = l[i - 1] + r[i + 1];
        if (i % 2 == 0)
            t = l[i - 2] + r[i + 2] + a[i + 1].first - a[i - 1].first;
        ans = min(ans, make_pair(t, a[i].second));
    }
    cout << ans.first << " " << ans.second;
}
