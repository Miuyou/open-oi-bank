#include <bits/stdc++.h>
using namespace std;
using LL = long long;
pair<LL, LL> a[605], b[605];
map<LL, LL, greater<LL>> c;
int main()
{
    int n, k;
    LL m;
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    for (int i = 1; i <= k; ++i)
        cin >> b[i].first >> b[i].second;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k; ++j)
        {
            LL &v = c[a[i].first + b[j].first];
            v = (v + a[i].second * b[j].second) % m;
        }
    }
    int cnt = 0;
    for (auto [e, v] : c)
        cnt += v != 0;
    cout << cnt << "\n";
    for (auto [e, v] : c)
        if (v)
            cout << e << " " << (v + m) % m << "\n";
}
