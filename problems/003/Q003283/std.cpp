#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
const int inf = 1000000000;
int f[N], g[N];
int main()
{
    int n, m, x = 1;
    cin >> n >> m;
    fill(f + 1, f + m, inf);
    for (int i = 1; i <= n; ++i)
    {
        int y;
        cin >> y;
        fill(g + 1, g + m + 1, inf);
        for (int j = 1; j <= m; ++j)
        {
            if (f[j] == inf)
                continue;
            int l = min(x, j), r = max(x, j);
            if (y < r)
                g[r] = min(g[r], f[j] + abs(y - l));
            if (y > l)
                g[l] = min(g[l], f[j] + abs(y - r));
        }
        copy(g + 1, g + m + 1, f + 1);
        x = y;
    }
    cout << *min_element(f + 1, f + m + 1);
}
