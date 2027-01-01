#include <bits/stdc++.h>
using namespace std;
map<long long, pair<int, int>> f;
int main()
{
    int n, p, q, len = 0;
    cin >> n >> p >> q;
    long long x = 0, ans = 0;
    f[0] = {1, 0};
    for (int i = 1, v; i <= n; ++i)
    {
        cin >> v;
        x += 1LL * q * v - p;
        auto &t = f[x];
        if (!t.first)
            t.second = i;
        ans += t.first;
        ++t.first;
        len = max(len, i - t.second);
    }
    cout << ans << " " << len;
}
