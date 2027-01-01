#include <bits/stdc++.h>
using namespace std;
long long a[600010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + m + 1);
    for (int i = 1; i <= m; ++i)
        a[i + m] = a[i] + n;
    long long ans = 1LL * m * (m - 1) * (m - 2) / 6;
    for (int i = 1, j = 1; i <= m; ++i)
    {
        j = max(i, j);
        while (j < i + m - 1 && 2 * (a[j + 1] - a[i]) <= n)
            ++j;
        ans -= 1LL * (j - i) * (j - i - 1) / 2;
    }
    cout << ans << "\n";
}
