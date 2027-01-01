#include <bits/stdc++.h>
using namespace std;
const int N = 100005, mod = 1000000007;
pair<int, int> a[N];
int r[N], p[N], f[2][N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].second >> a[i].first;
    sort(a + 1, a + n + 1);
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        r[i] = a[i].first;
        p[i] = lower_bound(r + 1, r + i, a[i].second) - r - 1;
        f[0][i] = 1;
    }
    for (int j = 1; j <= k; ++j)
    {
        int b = j & 1;
        f[b][0] = 0;
        for (int i = 1; i <= n; ++i)
            f[b][i] = (f[b][i - 1] + f[b ^ 1][p[i]]) % mod;
    }
    cout << f[k & 1][n];
}
