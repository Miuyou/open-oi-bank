#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long inf = 1LL << 60;
char a[N], b[N];
long long f[10], g[10];
int main()
{
    int n, m;
    cin >> n >> m >> (a + 1) >> (b + 1);
    fill(f + 1, f + m, inf);
    for (int i = 1; i <= n; ++i)
    {
        int p, q;
        cin >> p >> q;
        fill(g, g + m, inf);
        for (int s = 0; s < m; ++s)
        {
            if (f[s] == inf)
                continue;
            for (int x = 0; x < m; ++x)
            {
                int t = (s + x) % m;
                int y = (a[i] - b[i] + t + m) % m;
                g[t] = min(g[t], f[s] + 1LL * x * p + 1LL * y * q);
            }
        }
        for (int t = 0; t < m; ++t)
            f[t] = g[t];
    }
    cout << *min_element(f, f + m);
}
