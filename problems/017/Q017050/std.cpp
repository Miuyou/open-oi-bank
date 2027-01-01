#include <bits/stdc++.h>
using namespace std;
const int A = 100;
long long f[A + 1], g[A + 1];
int main()
{
    int n;
    cin >> n;
    fill(f + 1, f + A + 1, -1);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        long long w;
        cin >> a >> w;
        fill(g, g + A + 1, -1);
        for (int j = 0; j <= A; ++j)
        {
            if (f[j] < 0)
                continue;
            int s = a + j, k = i == n ? 0 : s / 2;
            for (int t = 0; t <= k; ++t)
                g[t] = max(g[t], f[j] + (s - 2 * t) * w);
        }
        copy(g, g + A + 1, f);
    }
    cout << f[0];
}
