#include <bits/stdc++.h>
using namespace std;
pair<int, int> a[200010];
int main()
{
    int n, k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    multiset<int> d;
    for (int i = 1; i <= n; ++i)
    {
        auto [l, r] = a[i];
        while (!d.empty() && *d.begin() < l)
            d.erase(d.begin());
        d.insert(r);
        if ((int)d.size() > k)
        {
            d.erase(prev(d.end()));
            ++ans;
        }
    }
    cout << ans;
}
