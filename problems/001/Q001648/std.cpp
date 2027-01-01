#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    int d = b[1] - a[1];
    for (int i = 2; i <= n; ++i)
        d = min(d, b[i] - a[i]);
    long long ans = 1;
    for (int i = n; i >= 1; --i)
    {
        int p = lower_bound(b + 1, b + n + 1, a[i] + d) - b;
        ans = ans * (i - p + 1) % mod;
    }
    cout << d << " " << ans;
}
