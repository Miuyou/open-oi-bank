#include <bits/stdc++.h>
using namespace std;
const int N = 45;
int a[N], b[N], c[N], d[N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i] >> c[i] >> d[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = max(1LL * a[i], f[i + 1] + g[i + 1] - c[i]);
        g[i] = max(1LL * b[i], 2 * f[i + 1] - d[i]);
    }
    cout << f[1];
}
