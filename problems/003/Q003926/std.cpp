#include <bits/stdc++.h>
using namespace std;
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int x[905], y[905];
using pii = pair<int, int>;
vector<pair<pii, pii>> p;
long long pairs(long long n)
{
    return n * (n - 1) / 2;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        cin >> x[i] >> y[i];
        for (int j = 0; j < i; ++j)
        {
            pii mid = {x[i] + x[j], y[i] + y[j]};
            p.push_back({mid, dir(x[i] - x[j], y[i] - y[j])});
        }
    }
    sort(p.begin(), p.end());
    long long ans = 0;
    for (int l = 0, r; l < (int)p.size(); l = r)
    {
        r = l;
        while (r < (int)p.size() && p[r].first == p[l].first)
        {
            int t = r++;
            while (r < (int)p.size() && p[r] == p[t])
                ++r;
            ans -= pairs(r - t);
        }
        ans += pairs(r - l);
    }
    cout << ans;
}
