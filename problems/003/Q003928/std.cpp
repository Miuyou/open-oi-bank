#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using key = pair<pii, pii>;
map<key, int> cnt;
set<key> seen;
pii normdir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    return {x, y};
}
pair<int, int> dir(int x, int y)
{
    if (x < 0 || (!x && y < 0))
        x = -x, y = -y;
    int g = gcd(x, y);
    return {x / g, y / g};
}
int x[605], y[605];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i];
        for (int j = 1; j < i; ++j)
        {
            pii mid = {x[i] + x[j], y[i] + y[j]};
            int u = x[i] - x[j], v = y[i] - y[j];
            int t = cnt[{mid, dir(-v, u)}];
            if (seen.count({mid, normdir(-v, u)}))
                --t;
            ans += t;
            ++cnt[{mid, dir(u, v)}];
            seen.insert({mid, normdir(u, v)});
        }
    }
    cout << ans;
}
