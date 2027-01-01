#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int a[510], f[N];
int main()
{
    int n, all = 1, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int t = all;
        for (int j = 0; j <= a[i]; ++j)
            t = (t - f[j] + mod) % mod;
        ans = (ans + t) % mod;
        for (int j = a[n]; j >= a[i]; --j)
            f[j] = (f[j] + f[j - a[i]]) % mod;
        all = 2 * all % mod;
    }
    cout << ans;
}
