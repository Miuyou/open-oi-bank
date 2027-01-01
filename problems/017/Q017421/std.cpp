#include <bits/stdc++.h>
using namespace std;
int g[1210], vis[32768];
int main()
{
    int n, k;
    cin >> n >> k;
    int ans = 0;
    for (int i = 2; i <= n; ++i)
    {
        for (int x = 1; x < i; ++x)
        {
            for (int y = x + 1; y <= i && y <= x + k; ++y)
            {
                int l = max(0, x - k - 1), r = max(0, i - y - k);
                int z = g[l] ^ g[r];
                vis[z] = i;
                if (i == n && !z)
                    ++ans;
            }
        }
        while (vis[g[i]] == i)
            ++g[i];
    }
    cout << ans;
}
