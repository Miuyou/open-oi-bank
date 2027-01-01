#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = max(0LL, f[i - 1]) + a[i];
    }
    g[3] = f[1] + a[3];
    long long ans = g[3];
    for (int i = 4; i <= n; ++i)
    {
        g[i] = max(f[i - 2], g[i - 1]) + a[i];
        ans = max(ans, g[i]);
    }
    cout << ans;
}
