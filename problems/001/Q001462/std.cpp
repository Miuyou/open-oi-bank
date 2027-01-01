#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long a[N], u[N], s[N], d[N], l[N], r[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &u[i]);
    for (int i = 1; i <= n - k + 1; ++i)
        scanf("%lld", &s[i]);
    for (int i = 1; i <= k; ++i)
        r[i] = u[i];
    for (int i = k + 1; i <= n; ++i)
    {
        d[i] = d[i - k] + s[i - k + 1] - s[i - k];
        int j = (i - 1) % k + 1;
        l[j] = max(l[j], -d[i]);
        r[j] = min(r[j], u[i] - d[i]);
    }
    long long need = s[1];
    for (int j = 1; j <= k; ++j)
    {
        if (l[j] > r[j])
        {
            cout << -1;
            return 0;
        }
        a[j] = l[j];
        need -= l[j];
    }
    for (int j = k; j && need > 0; --j)
    {
        long long add = min(need, r[j] - l[j]);
        a[j] += add;
        need -= add;
    }
    if (need != 0)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int j = (i - 1) % k + 1;
        printf("%lld%c", a[j] + d[i], i == n ? '\n' : ' ');
    }
}
