#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long s[N];
pair<long long, int> a[N];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
        a[i] = {s[i], i};
    }
    sort(a + 1, a + n);
    long long ans = 0;
    for (int i = 1; i <= n - 1 - l; ++i)
    {
        long long t = s[n] - s[i];
        auto x = lower_bound(a + 1, a + n, make_pair(t, i + l));
        auto y = upper_bound(a + 1, a + n, make_pair(t, min(i + r, n - 1)));
        ans += y - x;
    }
    cout << ans;
}
