#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[5005], g[5005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int s;
        cin >> s;
        fill(g, g + k + 1, 0);
        while (s--)
        {
            int w;
            cin >> w;
            for (int j = w; j <= k; ++j)
            {
                g[j] += f[j - w];
                if (g[j] >= mod)
                    g[j] -= mod;
            }
        }
        copy(g, g + k + 1, f);
    }
    cout << f[k];
}
