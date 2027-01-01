#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N];
map<pair<long long, int>, vector<pair<int, int>>> a;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r;
        cin >> l >> r;
        long long x = s[r] - s[l - 1];
        int d = r - l + 1, g = gcd(abs(x), d);
        a[{x / g, d / g}].push_back({l, r});
    }
    long long ans = 0;
    for (auto &p : a)
    {
        auto &v = p.second;
        sort(v.begin(), v.end());
        int k = v.size();
        ans += 1LL * k * (k - 1) / 2;
        vector<int> l;
        for (auto [x, y] : v)
            l.push_back(x);
        for (int i = 0; i < k; ++i)
        {
            auto it = upper_bound(l.begin(), l.end(), v[i].second);
            ans -= it - l.begin() - i - 1;
        }
    }
    cout << ans;
}
