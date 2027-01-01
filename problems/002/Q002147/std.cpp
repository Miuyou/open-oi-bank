#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    map<long long, long long> c;
    for (int i = 1; i <= n; ++i)
    {
        long long a, e;
        scanf("%lld%lld", &a, &e);
        c[e] += a;
    }
    vector<pair<long long, long long>> v;
    for (auto [x, y] : c)
        if (y)
            v.push_back({x, y});
    if (v.empty())
    {
        cout << "0\n";
        return 0;
    }
    long long d = v.front().first + v.back().first;
    int m = v.size();
    for (int i = 0; i < m; ++i)
        if (v[i].first + v[m - 1 - i].first != d || v[i].second != v[m - 1 - i].second)
        {
            cout << "-1\n";
            return 0;
        }
    cout << d << "\n";
}
