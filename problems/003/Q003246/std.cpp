#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long a[500005], b[500005];
int main()
{
    int r, k, s, n, m;
    cin >> r >> k >> s >> n >> m;
    for (int t = 1; t <= n + m; ++t)
    {
        int i, j, v;
        scanf("%d%d%d", &i, &j, &v);
        if (t <= n)
            a[j] = (a[j] + v) % mod;
        else
            b[i] = (b[i] + v) % mod;
    }
    long long ans = 0;
    for (int i = 1; i <= k; ++i)
        ans = (ans + a[i] * b[i]) % mod;
    cout << (ans + mod) % mod;
}
