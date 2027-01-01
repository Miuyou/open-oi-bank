#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 22;
int g[25], reach[N], ans[25];
bool ok[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        g[x - 1] |= 1 << (y - 1);
        g[y - 1] |= 1 << (x - 1);
    }
    int all = (1 << n) - 1;
    ok[0] = true;
    for (int s = 1; s <= all; ++s)
    {
        int t = s & (s - 1), x = __builtin_ctz(s);
        if (!ok[t] || (t & g[x]))
            continue;
        ok[s] = true;
        reach[s] = reach[t] | g[x];
        if ((s | reach[s]) == all)
            ++ans[n - __builtin_popcount(s)];
    }
    for (int i = 0; i <= n; ++i)
        cout << ans[i] << " ";
}
