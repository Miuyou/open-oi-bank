#include <bits/stdc++.h>
using namespace std;
int s[500010], cnt[1000010];
int main()
{
    int n, m, t, l, r;
    cin >> n >> m >> t >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        s[i] = (s[i - 1] + x % m + m) % m;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i >= l)
            ++cnt[s[i - l]];
        if (i > r)
            --cnt[s[i - r - 1]];
        ans += cnt[(s[i] - t + m) % m];
    }
    cout << ans;
}
