#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, ans = 0;
    long long sum = 0;
    multiset<int> a;
    vector<pair<int, int>> v;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a.insert(x);
    }
    while (m--)
    {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1)
        {
            auto it = a.lower_bound(l);
            if (it != a.end() && *it <= r)
                ++ans;
        }
        else
            v.push_back({r, l});
    }
    sort(v.begin(), v.end());
    for (auto [r, l] : v)
    {
        auto it = a.lower_bound(l);
        if (it == a.end() || *it > r)
            continue;
        ++ans;
        sum += *it;
        a.erase(it);
    }
    cout << ans << " " << sum;
}
