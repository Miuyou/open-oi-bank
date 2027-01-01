#include <bits/stdc++.h>
using namespace std;
int a[510], w[510];
vector<int> d;
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= k / i; ++i)
        if (k % i == 0)
        {
            d.push_back(i);
            if (i * i != k)
                d.push_back(k / i);
        }
    sort(d.begin(), d.end());
    int m = d.size();
    vector<pair<long long, int>> f(m, {1LL << 60, 0});
    f[0] = {0, 0};
    for (int i = 1; i <= n; ++i)
        for (int j = m - 1; j >= 0; --j)
        {
            int t = gcd(1LL * d[j] * a[i], 1LL * k);
            int p = lower_bound(d.begin(), d.end(), t) - d.begin();
            f[p] = min(f[p], make_pair(f[j].first + w[i], f[j].second + 1));
        }
    if (f.back().first == (1LL << 60))
        cout << "-1 -1";
    else
        cout << f.back().first << " " << f.back().second;
}
