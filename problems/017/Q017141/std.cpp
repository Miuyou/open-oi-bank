#include <bits/stdc++.h>
using namespace std;
int f[5010], g[5010];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    fill(f + 1, f + a + 1, -1);
    f[0] = b;
    for (int i = 1; i <= n; ++i)
    {
        int p, q, r;
        cin >> p >> q >> r;
        fill(g, g + a + 1, -1);
        for (int j = 0; j <= a; ++j)
        {
            if (f[j] < 0)
                continue;
            if (j + p <= a)
                g[j + p] = max(g[j + p], min(b, f[j] + r));
            if (f[j] >= q)
                g[j] = max(g[j], f[j] - q);
        }
        if (*max_element(g, g + a + 1) < 0)
        {
            cout << i - 1;
            return 0;
        }
        copy(g, g + a + 1, f);
    }
    cout << n;
}
