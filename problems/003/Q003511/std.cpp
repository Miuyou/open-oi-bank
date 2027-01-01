#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
long long f[N], g[N], s[N];
int q[N];
int main()
{
    int n, k, a, b;
    cin >> n >> k >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    for (int t = 1; t <= k; ++t)
    {
        int l = 0, r = 0;
        g[0] = -inf;
        for (int i = 1; i <= n; ++i)
        {
            int j = i - a;
            if (j >= 0 && f[j] != -inf)
            {
                while (l < r && f[q[r - 1]] - s[q[r - 1]] <= f[j] - s[j])
                    --r;
                q[r++] = j;
            }
            while (l < r && q[l] < i - b)
                ++l;
            g[i] = g[i - 1];
            if (l < r)
                g[i] = max(g[i], s[i] + f[q[l]] - s[q[l]]);
        }
        for (int i = 0; i <= n; ++i)
            f[i] = g[i];
    }
    if (f[n] == -inf)
        cout << "Impossible";
    else
        cout << f[n];
}
