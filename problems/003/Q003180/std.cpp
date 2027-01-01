#include <bits/stdc++.h>
using namespace std;
long long a[200005];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);
    int t = 1;
    while (t < n)
    {
        long long cost = (a[t + 1] - a[t]) * t;
        if (cost > k)
            break;
        k -= cost;
        ++t;
    }
    long long v = a[t] + k / t, r = k % t;
    long long ans = v * v * (t - r) + (v + 1) * (v + 1) * r;
    for (int i = t + 1; i <= n; ++i)
        ans += a[i] * a[i];
    cout << ans;
}
