#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int a[N], b[N];
long long x[N], y[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        cin >> b[j];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            long long v = 1LL * (a[i] / gcd(a[i], b[j])) * b[j];
            x[i] = gcd(x[i], v);
            y[j] = gcd(y[j], v);
            ans += v;
        }
    }
    for (int i = 1; i <= n; ++i)
        if (x[i] != a[i])
            ans = -1;
    for (int j = 1; j <= m; ++j)
        if (y[j] != b[j])
            ans = -1;
    cout << ans;
}
