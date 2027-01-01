#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[10010], g[10010];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(g, g + m + 1, -inf);
    while (n--)
    {
        int w, c, a;
        cin >> w >> c >> a;
        for (int j = m; j >= 0; --j)
        {
            long long v = -inf;
            if (j >= w + c)
                v = f[j - w - c] + a;
            if (j >= w && g[j - w] != -inf)
                v = max(v, g[j - w] + a);
            f[j] = max(f[j], g[j]);
            g[j] = v;
        }
    }
    cout << max(f[m], g[m]);
}
