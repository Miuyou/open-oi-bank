#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N], b[N];
int x[N], y[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%d", &a[i], &x[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%lld%d", &b[i], &y[i]);
    long long cur = 0, ans = 0;
    int i = 1, j = 1;
    while (i <= n && j <= m)
    {
        long long d = min(a[i], b[j]);
        if (x[i] == y[j])
            cur += d;
        else
            cur = 0;
        ans = max(ans, cur);
        a[i] -= d;
        b[j] -= d;
        if (a[i] == 0)
            ++i;
        if (b[j] == 0)
            ++j;
    }
    cout << ans;
}
