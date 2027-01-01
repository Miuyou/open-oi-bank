#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int p[N], d[N], t[N], mask[N], f[N], ans[N];
int main()
{
    int n, m;
    string s, c;
    cin >> n >> m >> s >> c;
    for (int i = 2; i <= m; ++i)
    {
        int l, r;
        cin >> p[i] >> l >> r >> t[i];
        d[i] = d[p[i]] + r - l + 1;
        if (t[i])
            mask[i] = 1 << (c[t[i] - 1] - '0');
    }
    for (int i = m; i >= 2; --i)
        mask[p[i]] |= mask[i];
    for (int i = 2; i <= m; ++i)
    {
        f[i] = f[p[i]];
        if (!f[i] && mask[i] != 3)
            f[i] = d[p[i]] + 1;
        if (t[i])
            ans[t[i]] = f[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
