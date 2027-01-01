#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> p[N];
vector<long long> s[N];
long long ways(int x, int i, int l, int r)
{
    auto &v = p[x];
    int a = l - 1, b = r + 1;
    if (i > 0)
        a = max(a, v[i - 1]);
    if (i + 2 < (int)v.size())
        b = min(b, v[i + 2]);
    return 1LL * (v[i] - a) * (b - v[i + 1]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[x].push_back(i);
    }
    for (int x = 1; x <= 200000; ++x)
    {
        int m = p[x].size();
        s[x].resize(m);
        for (int i = 0; i + 1 < m; ++i)
            s[x][i + 1] = s[x][i] + ways(x, i, 1, n);
    }
    while (q--)
    {
        int l, r, x;
        cin >> l >> r >> x;
        auto &v = p[x];
        int a = lower_bound(v.begin(), v.end(), l) - v.begin();
        int b = upper_bound(v.begin(), v.end(), r) - v.begin() - 1;
        if (a >= b)
        {
            cout << 0 << "\n";
            continue;
        }
        long long ans = ways(x, a, l, r);
        if (a + 1 < b)
            ans += ways(x, b - 1, l, r) + s[x][b - 1] - s[x][a + 1];
        cout << ans << "\n";
    }
}
