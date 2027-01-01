#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[10010];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(f + 1, f + m + 1, -inf);
    long long ans = -inf;
    while (n--)
    {
        int t;
        long long w;
        cin >> t >> w;
        if (t > m)
            continue;
        if (f[m - t] != -inf)
            ans = max(ans, f[m - t] + 2 * w);
        for (int j = m; j >= t; --j)
            if (f[j - t] != -inf)
                f[j] = max(f[j], f[j - t] + w);
    }
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
