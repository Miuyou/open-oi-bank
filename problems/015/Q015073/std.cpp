#include <bits/stdc++.h>
using namespace std;
using Key = tuple<long long, long long, int>;
Key p[200010];
int main()
{
    int n, l, r, k;
    cin >> n >> l >> r >> k;
    long long x = 0, y = 0, ans = 0;
    map<Key, int> cnt;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        x += a;
        y += b;
        p[i] = {x, y, i % k};
        if (i >= l)
            ++cnt[p[i - l]];
        if (i > r)
            --cnt[p[i - r - 1]];
        ans += cnt[p[i]];
    }
    cout << ans;
}
