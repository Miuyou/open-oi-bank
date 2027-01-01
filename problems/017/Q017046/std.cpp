#include <bits/stdc++.h>
using namespace std;
int f[110], g[110];
int main()
{
    int n, m, pre = -1;
    cin >> n >> m;
    long long ans = 0;
    while (n--)
    {
        int x;
        cin >> x;
        fill(g, g + m, 0);
        g[x % m] = 1;
        if (x != pre)
            for (int r = 0; r < m; ++r)
                g[(r + x) % m] += f[r];
        ans += g[0];
        copy(g, g + m, f);
        pre = x;
    }
    cout << ans;
}
