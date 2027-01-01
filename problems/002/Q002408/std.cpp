#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const int mod = 1000000007;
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
        s[0] = f[0];
        for (int j = 1; j <= k; ++j)
            s[j] = (s[j - 1] + f[j]) % mod;
        for (int j = l; j <= k; ++j)
        {
            int x = s[j - l];
            if (j > r)
                x = (x - s[j - r - 1] + mod) % mod;
            f[j] = (f[j] + x) % mod;
        }
    }
    cout << f[k];
}
