#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 14;
const long long inf = 1LL << 60;
long long f[M], g[M];
int main()
{
    int n, m;
    cin >> n >> m;
    int all = (1 << m) - 1;
    fill(f, f + all, inf);
    while (n--)
    {
        int k;
        cin >> k;
        fill(g, g + all + 1, inf);
        while (k--)
        {
            int a, c;
            cin >> a >> c;
            for (int s = 0; s <= all; ++s)
            {
                int t = s & a;
                g[t] = min(g[t], min(f[s], g[s]) + c);
            }
        }
        copy(g, g + all + 1, f);
    }
    long long ans = inf;
    for (int i = 0; i < m; ++i)
        ans = min(ans, f[1 << i]);
    cout << (ans == inf ? -1 : ans);
}
