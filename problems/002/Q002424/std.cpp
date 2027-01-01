#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
int a[510], f[N], g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] <= c)
            g[a[i]]++;
    }
    sort(a + 1, a + n + 1);
    f[0] = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] > c)
            break;
        g[a[i]]--;
        for (int j = 0; j <= c; ++j)
            ans = (ans + 1LL * f[j] * g[c - j]) % mod;
        for (int j = c; j >= a[i]; --j)
            f[j] = (f[j] + f[j - a[i]]) % mod;
    }
    cout << ans;
}
