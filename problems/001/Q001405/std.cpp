#include <bits/stdc++.h>
using namespace std;
long long f[20010], g[20010];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        for (int j = w; j <= c; ++j)
            f[j] = max(f[j], f[j - w] + v);
        for (int j = c; j >= w; --j)
            g[j] = max(g[j], g[j - w] + v);
    }
    for (int i = 1; i <= c; ++i)
        if (f[i] != g[i])
        {
            cout << i << " " << f[i] << " " << g[i];
            return 0;
        }
    cout << 0;
}
