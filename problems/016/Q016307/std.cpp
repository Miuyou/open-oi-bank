#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
vector<pair<int, int>> seg[65];
int l[N], f[N], c[N];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int a, d, k;
        cin >> a >> d >> k;
        seg[d].push_back({a, a + k * d});
        m = max(m, d);
    }
    fill(c + 1, c + n + 1, 1);
    for (int d = 1; d <= m; ++d)
    {
        for (int i = 1; i <= n; ++i)
            l[i] = i;
        for (auto [a, b] : seg[d])
            l[b] = min(l[b], a);
        for (int i = n; i > d; --i)
        {
            if (l[i] == i)
                continue;
            int j = i - d;
            l[j] = min(l[j], l[i]);
            if (f[i] < f[j] + 1)
            {
                f[i] = f[j] + 1;
                c[i] = c[j];
            }
            else if (f[i] == f[j] + 1)
                c[i] = (c[i] + c[j]) % mod;
        }
    }
    int h = *max_element(f + 1, f + n + 1), ans = 0;
    for (int i = 1; i <= n; ++i)
        if (f[i] == h)
            ans = (ans + c[i]) % mod;
    cout << h << " " << ans;
}
