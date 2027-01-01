#include <bits/stdc++.h>
using namespace std;
using pii = pair<long long, long long>;
set<pii> s;
long long x[1230], y[1230];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        s.insert({x[i], y[i]});
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            if (i == j)
                continue;
            long long u = y[i] - y[j], v = x[j] - x[i];
            if (s.count({x[i] + u, y[i] + v}) && s.count({x[j] + u, y[j] + v}))
                ++ans;
        }
    }
    cout << ans / 4;
}
