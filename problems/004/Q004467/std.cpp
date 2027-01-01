#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 18;
int a[N], cnt[N + 1];
int main()
{
    int h;
    cin >> h;
    int n = 1 << h;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int d = 1; d < n; d *= 2)
    {
        long long ans = 0;
        for (int l = 0; l < n; l += 2 * d)
        {
            for (int i = l; i < l + d; ++i)
                ++cnt[a[i]];
            for (int i = l + d; i < l + 2 * d; ++i)
                ans += cnt[a[i]];
            for (int i = l; i < l + d; ++i)
                cnt[a[i]] = 0;
        }
        cout << ans << (d * 2 < n ? ' ' : '\n');
    }
}
