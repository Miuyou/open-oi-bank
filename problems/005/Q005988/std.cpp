#include <bits/stdc++.h>
using namespace std;
int f[500010], cnt[500010], w[500010];
int main()
{
    string s;
    int l, r, m, t;
    cin >> s >> l >> r >> m >> t;
    int n = s.size();
    w[n] = 1 % m;
    for (int i = n - 1; i >= 0; --i)
    {
        w[i] = 10 * w[i + 1] % m;
        f[i] = (f[i + 1] + w[i + 1] * (s[i] - '0')) % m;
    }
    long long ans = 0;
    for (int j = l; j <= n; ++j)
    {
        ++cnt[f[j - l]];
        if (j > r)
            --cnt[f[j - r - 1]];
        ans += cnt[(f[j] + 1LL * t * w[j]) % m];
    }
    cout << ans;
}
