#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[205], f[100005];
int main()
{
    int n, k, t;
    cin >> n >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    f[0] = 1;
    for (int j = 1; j <= k; ++j)
        for (int i = 1; i <= n; ++i)
            if (a[i] <= j)
                f[j] = (f[j] + f[j - a[i]]) % mod;
    long long ans = 0;
    for (int j = 0; j <= k - a[t]; ++j)
        ans = (ans + 1LL * f[j] * f[k - a[t] - j]) % mod;
    cout << ans;
}
