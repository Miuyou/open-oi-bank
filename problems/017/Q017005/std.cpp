#include <bits/stdc++.h>
using namespace std;
const int N = 30010, mod = 998244353;
int f[N];
pair<int, int> q[510];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        cin >> a >> b;
        q[i] = {a + b, a};
    }
    sort(q + 1, q + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        auto [d, a] = q[i];
        for (int j = min(d, r); j >= a; --j)
            f[j] = (f[j] + f[j - a]) % mod;
    }
    int ans = 0;
    for (int j = l; j <= r; ++j)
        ans = (ans + f[j]) % mod;
    cout << ans;
}
