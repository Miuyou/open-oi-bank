#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<ll> a[2];
int main()
{
    int n;
    ll l, r, ans = 0;
    cin >> n >> l >> r;
    while (n--)
    {
        ll x;
        scanf("%lld", &x);
        a[x % 2 != 0].push_back(x);
    }
    for (auto &v : a)
    {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        for (auto i = v.begin(); i != v.end(); ++i)
            ans += upper_bound(i + 1, v.end(), 2 * r - *i) - lower_bound(i + 1, v.end(), 2 * l - *i);
    }
    cout << ans << "\n";
}
