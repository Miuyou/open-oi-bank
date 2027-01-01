#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<pair<int, int>> v;
ll findPos(ll k)
{
    int c = 0, last = v[0].first;
    for (auto [x, d] : v)
    {
        ll s = 1LL * (x - last) * c;
        if (k <= s)
            return last + (k - 1) / c;
        k -= s;
        last = x;
        c += d;
    }
    return 0;
}
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    ll sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        v.push_back({l, 1});
        v.push_back({r + 1, -1});
        sum += r - l + 1;
    }
    sort(v.begin(), v.end());
    cout << findPos((sum * b + a + b - 1) / (a + b)) << " " << findPos(sum * b / (a + b) + 1);
}
