#include <bits/stdc++.h>
using namespace std;
using Key = pair<long long, int>;
map<Key, int> a, b;

int countBest(const map<Key, int> &f)
{
    long long last = -1;
    int ans = 0, mx = 0;
    for (auto [key, cnt] : f)
    {
        if (key.first != last)
        {
            ans += mx;
            mx = 0;
            last = key.first;
        }
        mx = max(mx, cnt);
    }
    return ans + mx;
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y, u, v[2];
        cin >> x >> y >> u >> v[0] >> v[1];
        int r = (y + u) % 2;
        ++a[{y, x}];
        ++b[{4LL * y + 2 * u + v[r], x}];
    }
    cout << countBest(a) << " " << countBest(b) << "\n";
    return 0;
}
