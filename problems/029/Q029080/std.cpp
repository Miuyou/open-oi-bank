#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll M = 1000000000000LL;
int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
vector<pair<ll, ll>> a, rec;

void dfs(int i, int limit, ll x, ll d)
{
    a.push_back({x, d});
    if (i == 11)
        return;
    for (int j = 1; j <= limit; ++j)
    {
        if (x > M / p[i])
            break;
        x *= p[i];
        dfs(i + 1, j, x, d * (j + 1));
    }
}

int main()
{
    int T;
    cin >> T;
    dfs(0, 39, 1, 1);
    sort(a.begin(), a.end());
    for (auto [x, d] : a)
        if (rec.empty() || d > rec.back().second)
            rec.push_back({x, d});
    rec.push_back({M + 1, 0});
    while (T--)
    {
        ll n;
        cin >> n;
        ll best = 1, days = 0;
        for (int i = 0;; ++i)
        {
            auto [x, d] = rec[i];
            ll end = min(n + 1, rec[i + 1].first);
            if (end - x > days)
            {
                best = x;
                days = end - x;
            }
            if (end == n + 1)
            {
                cout << x << ' ' << d << ' ' << best << ' ' << days << '\n';
                break;
            }
        }
    }
}
