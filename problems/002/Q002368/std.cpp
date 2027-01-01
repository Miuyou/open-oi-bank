#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int f[N], g[N];
int main()
{
    int n, s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        fill(g, g + s + w + 1, -1);
        for (int j = 0; j <= s; ++j)
        {
            if (f[j] < 0)
                continue;
            g[j] = max(g[j], f[j]);
            g[j + w] = max(g[j + w], f[j]);
            int d = abs(j - w);
            g[d] = max(g[d], f[j] + min(j, w));
        }
        s += w;
        copy(g, g + s + 1, f);
    }
    cout << (f[0] ? f[0] : -1);
}
