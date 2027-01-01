#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
long long f[N], g[N], h[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int k, b;
        cin >> k >> b;
        fill(g, g + c + 1, -1);
        fill(h, h + c + 1, -1);
        while (k--)
        {
            int p, v;
            cin >> p >> v;
            for (int j = c; j >= p; --j)
            {
                long long x = max(g[j - p], h[j - p]);
                if (x >= 0)
                    h[j] = max(h[j], x + v);
                if (j >= b + p)
                    g[j] = max(g[j], f[j - b - p] + v);
            }
        }
        for (int j = 0; j <= c; ++j)
            f[j] = max(f[j], h[j]);
    }
    cout << f[c];
}
