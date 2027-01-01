#include <bits/stdc++.h>
using namespace std;
const int N = 12;
int x[N], y[N], w[N], z[N];
long long f[1 << N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> x[i] >> y[i] >> w[i];
    for (int j = 0; j < n; ++j)
        cin >> z[j];
    vector<int> a = {0, m};
    for (int i = 0; i < n; ++i)
        if (y[i])
        {
            for (int j = 0; j < n; ++j)
            {
                int d = z[j] - x[i];
                if (d < 0 || d > 1LL * m * y[i])
                    continue;
                a.push_back(d / y[i]);
                a.push_back((d + y[i] - 1) / y[i]);
            }
        }
    int all = (1 << n) - 1;
    long long ans = LLONG_MAX;
    for (int t : a)
    {
        fill(f + 1, f + all + 1, LLONG_MAX);
        for (int s = 0; s < all; ++s)
        {
            int i = __builtin_popcount(s);
            long long v = x[i] + 1LL * t * y[i];
            for (int j = 0; j < n; ++j)
                if (!(s >> j & 1))
                {
                    int u = s | (1 << j);
                    f[u] = min(f[u], f[s] + w[i] * abs(v - z[j]));
                }
        }
        ans = min(ans, f[all]);
    }
    cout << ans;
}
