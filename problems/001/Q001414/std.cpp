#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int r[2010];
vector<int> a[2010];
pair<int, int> p[2010];
long long calc(long long n)
{
    return n * (n + 1) / 2 % mod;
}
int main()
{
    int n, m, k, t = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
        cin >> p[i].first >> p[i].second;
    sort(p + 1, p + k + 1);
    for (int i = 1; i <= k; ++i)
    {
        if (p[i].first != r[t])
            r[++t] = p[i].first;
        a[t].push_back(p[i].second);
    }
    r[t + 1] = n + 1;
    long long ans = 0;
    for (int i = 1; i <= t + 1; ++i)
    {
        ans = (ans + calc(r[i] - r[i - 1] - 1) * calc(m)) % mod;
        set<int> s = {0, m + 1};
        long long w = calc(m);
        for (int j = i; j <= t; ++j)
        {
            for (int x : a[j])
            {
                auto it = s.insert(x);
                if (!it.second)
                    continue;
                int l = *prev(it.first), h = *next(it.first);
                w = (w - 1LL * (x - l) * (h - x) % mod + mod) % mod;
            }
            ans = (ans + w * (r[i] - r[i - 1]) % mod * (r[j + 1] - r[j])) % mod;
        }
    }
    cout << ans;
}
