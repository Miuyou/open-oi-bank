#include <bits/stdc++.h>
using namespace std;
long long a[500010];
long long pairs(long long x)
{
    return x * (x - 1) / 2;
}
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= d; ++j)
        {
            int x;
            scanf("%d", &x);
            a[i] = 2 * a[i] + (x % 2 != 0);
        }
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int i = 1, j; i <= n; i = j)
    {
        j = i + 1;
        while (j <= n && a[i] == a[j])
            ++j;
        ans += pairs(j - i);
    }
    long long m = 1LL << d, q = n / m, r = n % m;
    cout << ans << " " << (m - r) * pairs(q) + r * pairs(q + 1) << "\n";
}
