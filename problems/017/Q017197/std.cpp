#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N], l[N], r[N], a[N], b[N];
int main()
{
    int n;
    long long m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long d;
        cin >> l[i] >> r[i] >> d;
        l[i] -= s[i - 1];
        r[i] -= s[i - 1];
        s[i] = s[i - 1] + d;
        a[i] = i == 1 ? l[i] : max(a[i - 1], l[i]);
        b[i] = i == 1 ? r[i] : min(b[i - 1], r[i]);
    }
    for (int i = n - 1; i; --i)
    {
        l[i] = max(l[i], l[i + 1]);
        r[i] = min(r[i], r[i + 1]);
    }
    long long ans = 0;
    for (int k = 1; k <= n; ++k)
    {
        long long x = l[k], y = r[k];
        if (k > 1)
        {
            x = max(x, a[k - 1] - s[n]);
            y = min(y, b[k - 1] - s[n]);
        }
        x = max({x + s[k - 1], 0LL, -s[n]});
        y = min({y + s[k - 1], m, m - s[n]});
        ans += max(0LL, y - x + 1);
    }
    cout << ans;
}
