#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
long long f[N];
int g[N];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int j = 1; j <= c; ++j)
        f[j] = -1;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        for (int j = c; j >= w; --j)
        {
            if (f[j - w] == -1)
                continue;
            long long x = f[j - w] + v;
            int y = g[j - w] + 1;
            if (x > f[j] || (x == f[j] && y < g[j]))
            {
                f[j] = x;
                g[j] = y;
            }
        }
    }
    int ans = 0;
    for (int j = 1; j <= c; ++j)
    {
        if (f[j] > f[ans] || (f[j] == f[ans] && g[j] < g[ans]))
            ans = j;
    }
    cout << f[ans] << " " << g[ans] << " " << ans;
}
