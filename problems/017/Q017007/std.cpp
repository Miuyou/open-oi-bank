#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int f[N];
int main()
{
    int n, m;
    cin >> n >> m;
    int ans = 0;
    long long b = 0;
    f[0] = 1;
    for (int k = 1;; ++k)
    {
        b += m + 1LL * k * (k - 1) / 2;
        if (b > n)
            break;
        for (int s = k; s <= n; ++s)
            f[s] = (f[s] + f[s - k]) % mod;
        ans = (ans + f[n - b]) % mod;
    }
    cout << ans;
}
