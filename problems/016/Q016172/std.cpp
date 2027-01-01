#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 1000010;
int p[N], mu[N];
ll f[N], ans[N];
int main()
{
    int q, m = 1;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        cin >> p[i];
        m = max(m, p[i]);
    }
    if (m >= 9)
        f[9] = 1;
    for (int v : {2, 4, 3})
    {
        for (int i = v; i <= m; ++i)
            f[i] += f[i - v];
    }
    mu[1] = 1;
    for (int d = 1; d <= m; ++d)
    {
        for (int j = d + d; j <= m; j += d)
            mu[j] -= mu[d];
        if (!mu[d])
            continue;
        for (int j = d; j <= m; j += d)
            ans[j] += mu[d] * f[j / d];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[p[i]] << "\n";
}
