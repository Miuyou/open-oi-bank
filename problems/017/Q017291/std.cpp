#include <bits/stdc++.h>
using namespace std;
const int N = 50010, mod = 1000000007;
int f[N], s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        for (int j = 0; j <= k; ++j)
            s[j + 1] = (s[j] + f[j]) % mod;
        for (int j = l; j <= k; ++j)
        {
            int t = (s[j - l + 1] - s[max(0, j - r)] + mod) % mod;
            f[j] = (f[j] + t) % mod;
        }
    }
    cout << f[k];
}
