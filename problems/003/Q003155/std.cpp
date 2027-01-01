#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long a[500010];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    if (k == 1)
    {
        cout << "0\n";
        return 0;
    }
    sort(a + 1, a + n + 1);
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans = (ans + a[i] * (i - 1) - sum) % mod;
        sum += a[i];
    }
    ans = ans * 2 % mod;
    for (int i = n - k + 1; i <= n - 2; ++i)
        ans = ans * i % mod;
    cout << ans << "\n";
}
