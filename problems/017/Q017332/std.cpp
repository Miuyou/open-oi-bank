#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int b[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    long long f[2] = {1, 0};
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        long long g[2] = {};
        for (int u = 0; u < 2; ++u)
        {
            for (int v = 0; v < 2; ++v)
            {
                int t = d + b[i] * v - u;
                int l = max(0, t - b[i] + 1), r = min(b[i] - 1, t);
                if (l > r)
                    continue;
                int cnt = r - l + 1 - (t % 2 == 0);
                g[v] = (g[v] + f[u] * cnt) % mod;
            }
        }
        copy(g, g + 2, f);
    }
    cout << f[0];
}
