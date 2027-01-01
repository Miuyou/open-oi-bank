#include <bits/stdc++.h>
using namespace std;
const int N = 3005;
const int mod = 1000000007;
int c, f[N], g[N], h[N];
void choose(int k)
{
    copy(g, g + c + 1, h);
    while (k--)
    {
        int x;
        cin >> x;
        for (int j = x; j <= c; ++j)
            h[j] = (h[j] + g[j - x]) % mod;
    }
    copy(h, h + c + 1, g);
}
int main()
{
    int n;
    cin >> n >> c;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p, u, v;
        cin >> p >> u >> v;
        fill(g, g + c + 1, 0);
        for (int j = p; j <= c; ++j)
            g[j] = f[j - p];
        choose(u);
        choose(v);
        for (int j = 0; j <= c; ++j)
            f[j] = (f[j] + g[j]) % mod;
    }
    cout << f[c];
}
