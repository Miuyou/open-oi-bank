#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const long long inf = 1000000000000000000LL;
int a[N];
long long f[N], l[N], r[N];
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int j = 1; j <= m; ++j)
        f[j] = -inf;
    f[s] = 0;
    l[0] = r[m + 1] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            cin >> a[j];
        for (int j = 1; j <= m; ++j)
            l[j] = max(f[j], l[j - 1]) + a[j];
        for (int j = m; j >= 1; --j)
            r[j] = max(f[j], r[j + 1]) + a[j];
        for (int j = 1; j <= m; ++j)
            f[j] = max(l[j], r[j]);
    }
    cout << f[t];
}
