#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
pair<int, int> a[3005];
long long f[3005];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].first >> a[i].second;
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        auto [h, r] = a[i];
        for (int j = min(h, k); j >= 0; --j)
        {
            long long x = h - j;
            if (j < k && r >= 1)
                f[j + 1] = (f[j + 1] + f[j] * x) % mod;
            if (j + 2 <= k && r == 2 && x >= 2)
                f[j + 2] = (f[j + 2] + f[j] * (x * (x - 1) / 2 % mod)) % mod;
        }
    }
    cout << f[k];
}
