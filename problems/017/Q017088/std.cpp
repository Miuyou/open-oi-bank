#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[110], g[110];
int main()
{
    int n, k;
    cin >> n >> k;
    fill(f + 1, f + k + 1, inf);
    while (n--)
    {
        int d, h;
        long long c;
        cin >> d >> h >> c;
        fill(g, g + k + 1, inf);
        for (int s = 0; s <= k; ++s)
        {
            if (f[s] == inf)
                continue;
            int need = max(0, d - s);
            for (int t = 0; t <= k; ++t)
            {
                int x = (need + t + h - 1) / h;
                g[t] = min(g[t], f[s] + x * c);
            }
        }
        copy(g, g + k + 1, f);
    }
    cout << f[0];
}
