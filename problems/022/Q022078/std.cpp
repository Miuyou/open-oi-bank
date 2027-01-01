#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int p[N], h[N], a[N];
long long w[N];
vector<pair<long long, int>> e[N];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        int t;
        cin >> t;
        w[t] += a[i];
    }
    for (int i = 1; i <= m; ++i)
        cin >> p[i] >> h[i];
    for (int i = m; i >= 1; --i)
    {
        w[p[i]] += w[i];
        e[h[p[i]] + 1].push_back({w[i], 1});
        e[h[i] + 1].push_back({w[i], -1});
    }
    map<long long, int> cnt;
    for (int i = 1; i <= n; ++i)
    {
        for (auto [x, d] : e[i])
        {
            cnt[x] += d;
            if (!cnt[x])
                cnt.erase(x);
        }
        auto [best, num] = *cnt.rbegin();
        cout << best << " " << num << "\n";
    }
}
