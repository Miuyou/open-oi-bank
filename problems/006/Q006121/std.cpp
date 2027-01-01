#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int bit[110], f[32];
bool vis[110];
int main()
{
    int cnt = 0;
    for (int i = 2; i <= 100; ++i)
        if (!vis[i])
        {
            for (int j = i; j <= 100; j += i)
                vis[j] = 1;
            for (int x = i; x <= 100; x *= i)
                for (int j = x; j <= 100; j += x)
                    bit[j] ^= 1 << cnt;
            ++cnt;
        }
    int n, ans = 1;
    cin >> n;
    while (n--)
    {
        int v;
        cin >> v;
        int x = bit[v];
        for (int i = cnt - 1; i >= 0; --i)
            if (x >> i & 1)
            {
                if (!f[i])
                {
                    f[i] = x;
                    break;
                }
                x ^= f[i];
            }
        if (!x)
            ans = ans * 2 % mod;
    }
    cout << ans - 1;
}
