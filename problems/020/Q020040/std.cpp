#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010, V = 2000;
int a[N];
ll cnt[V + 1], diff[10 * V + 1], same[10 * V + 1];
ll ways(int t, int d)
{
    if (t < 0 || t % d || t / d > V)
        return 0;
    return cnt[t / d];
}
ll lookup(ll s[], int x)
{
    return x < 0 || x > 10 * V ? 0 : s[x];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++cnt[a[i]];
    }
    for (int x = 0; x <= V; ++x)
        if (cnt[x])
            for (int c = 0; c <= V; ++c)
                if (cnt[c])
                {
                    diff[2 * c + 2 * x] += cnt[x] * cnt[c];
                    same[6 * c + 4 * x] += cnt[x] * cnt[c];
                }
    while (q--)
    {
        int j, k, t;
        cin >> j >> k >> t;
        int y = a[j], z = a[k];
        ll ans;
        if (j != k)
        {
            ans = lookup(diff, t - y - 2 * z);
            ans -= ways(t - 3 * y - 2 * z, 2);
            ans -= ways(t - y - 4 * z, 2);
            ans += ways(t - 4 * y - 3 * z, 3);
            ans += ways(t - y - 4 * z, 3);
        }
        else
        {
            ans = lookup(same, t - 4 * y);
            ans -= ways(t - 10 * y, 4);
            ans += ways(t - 16 * y, 8);
        }
        cout << ans << "\n";
    }
}
