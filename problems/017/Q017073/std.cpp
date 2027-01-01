#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 1000000007;
int f[N], s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, t;
        cin >> l >> r >> t;
        if (i == 1)
        {
            f[1] = 1;
            continue;
        }
        for (int j = 1; j < i; ++j)
            s[j] = (s[j - 1] + f[j]) % mod;
        for (int j = 1; j <= i; ++j)
        {
            if (j < l || j > r)
                f[j] = 0;
            else if (t == 1)
                f[j] = s[j - 1];
            else if (t == 2)
                f[j] = (s[i - 1] - s[j - 1] + mod) % mod;
            else
                f[j] = s[i - 1];
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans;
}
