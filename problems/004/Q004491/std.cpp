#include <bits/stdc++.h>
using namespace std;
long long gain[200010];
int main()
{
    int n, q;
    long long m;
    cin >> n >> q >> m;
    long long ans = 0;
    while (q--)
    {
        int x, d;
        cin >> x >> d;
        int t = (n - x) / d;
        gain[d] += t;
        ans += t + 1;
    }
    vector<pair<long long, int>> v;
    for (int i = 1; i <= n; ++i)
        if (gain[i] > n)
            v.push_back({n - gain[i], i});
    sort(v.begin(), v.end());
    vector<int> take;
    for (auto p : v)
    {
        if (m < n)
            break;
        m -= n;
        ans += p.first;
        take.push_back(p.second);
    }
    sort(take.begin(), take.end());
    cout << ans << " " << take.size();
    for (int x : take)
        cout << " " << x;
}
