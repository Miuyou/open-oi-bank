#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int l[N], r[N], c[N], p[N], ans[N];
long long f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
        cin >> l[j] >> r[j] >> c[j];
    for (int i = n; i >= 1; --i)
    {
        f[i] = 1LL << 60;
        for (int j = 1; j <= m; ++j)
        {
            if (l[j] > i || r[j] < i)
                continue;
            long long v = c[j] + f[r[j] + 1];
            if (v < f[i])
                f[i] = v, p[i] = j;
        }
    }
    if (!p[1])
    {
        cout << -1;
        return 0;
    }
    int t = 0;
    for (int i = 1; i <= n; i = r[p[i]] + 1)
        ans[++t] = p[i];
    cout << f[1] << " " << t << '\n';
    for (int i = 1; i <= t; ++i)
        cout << ans[i] << " ";
}
