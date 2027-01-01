#include <bits/stdc++.h>
using namespace std;
int a[5010], g[5010], pos[16384];
int main()
{
    int n, c = 0, s = 0;
    cin >> n;
    fill(pos, pos + 16384, -1);
    pos[0] = 0;
    for (int i = 1; i < 2 * n; ++i)
        if (__builtin_parity(i))
        {
            g[++c] = i;
            pos[i] = c;
        }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] & 1)
            s ^= g[i];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i])
        {
            for (int y = 0; y < i; ++y)
            {
                int z = pos[s ^ g[i] ^ g[y]];
                if (y <= z && z < i)
                    ans += a[i];
            }
        }
    cout << ans;
}
