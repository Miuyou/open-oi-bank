#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 998244353;
int f[N], s[N];
int get(int l, int r, int n)
{
    l = max(l, 1);
    r = min(r, n);
    if (l > r)
        return 0;
    return (s[r] - s[l - 1] + mod) % mod;
}
int main()
{
    int n;
    cin >> n;
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r;
        for (int j = 1; j < i; ++j)
            s[j] = (s[j - 1] + f[j]) % mod;
        for (int j = 1; j <= i; ++j)
            f[j] = (get(j - r, j - l, i - 1) + get(j + l - 1, j + r - 1, i - 1)) % mod;
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans;
}
