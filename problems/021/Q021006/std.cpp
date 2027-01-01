#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long s[N], w[N], c[N];
pair<long long, int> a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
        a[i] = {s[i], i};
    }
    if (s[n] % 2)
    {
        cout << 0;
        return 0;
    }
    long long h = s[n] / 2;
    for (int i = 1; i < n; ++i)
        c[i] = c[i - 1] + (s[i] == h);
    sort(a + 1, a + n);
    for (int i = 1; i < n; ++i)
        w[i] = w[i - 1] + c[a[i].second - 1];
    long long ans = 0;
    for (int i = 1; i <= n - 3; ++i)
    {
        long long t = s[i] + h;
        int l = lower_bound(a + 1, a + n, make_pair(t, i + 1)) - a;
        int r = upper_bound(a + 1, a + n, make_pair(t, n - 1)) - a;
        ans += w[r - 1] - w[l - 1] - (r - l) * c[i];
    }
    cout << ans;
}
