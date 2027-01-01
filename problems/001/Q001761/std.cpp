#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200000 + 10;
ll s[N], d[N], l[N], r[N];
int main()
{
    int n, k;
    ll b;
    cin >> n >> k >> b;
    for (int i = 1; i <= n - k + 1; ++i)
        scanf("%lld", &s[i]);
    for (int i = 1; i <= k; ++i)
        r[i] = b;
    for (int i = k + 1; i <= n; ++i)
    {
        int j = (i - 1) % k + 1;
        d[i] = d[i - k] + s[i - k + 1] - s[i - k];
        l[j] = max(l[j], -d[i]);
        r[j] = min(r[j], b - d[i]);
    }
    ll left = s[1];
    for (int i = 1; i <= k; ++i)
    {
        if (l[i] > r[i])
        {
            cout << -1;
            return 0;
        }
        left -= l[i];
    }
    if (left < 0)
    {
        cout << -1;
        return 0;
    }
    for (int i = k; i >= 1; --i)
    {
        ll add = min(left, r[i] - l[i]);
        l[i] += add;
        left -= add;
    }
    if (left)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", l[(i - 1) % k + 1] + d[i], i == n ? '\n' : ' ');
}
