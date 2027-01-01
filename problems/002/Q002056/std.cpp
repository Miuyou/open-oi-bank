#include <bits/stdc++.h>
using namespace std;
int cnt[10];
int main()
{
    int n, m;
    cin >> n >> m;
    map<vector<int>, pair<int, int>> f;
    long long ans = 0;
    int best = 0;
    for (int i = 0; i <= n; ++i)
    {
        if (i)
        {
            long long x;
            scanf("%lld", &x);
            ++cnt[(x % m + m) % m];
        }
        vector<int> d;
        for (int r = 1; r < m; ++r)
            d.push_back(cnt[r] - cnt[0]);
        auto &u = f[d];
        if (!u.first)
            u.second = i;
        ans += u.first;
        best = max(best, i - u.second);
        ++u.first;
    }
    cout << ans << ' ' << best;
}
