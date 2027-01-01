#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
int p[N], d[N], a[N];
bool vis[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 1;
    for (int s = 1; s <= n; ++s)
    {
        if (vis[s])
            continue;
        int x = s, t = 0, z = -1;
        do
        {
            vis[x] = true;
            if (a[x] != -1)
            {
                int u = (a[x] - t + k) % k;
                if (z != -1 && z != u)
                {
                    cout << 0;
                    return 0;
                }
                z = u;
            }
            t = (t + d[x]) % k;
            x = p[x];
        } while (x != s);
        if (t)
        {
            cout << 0;
            return 0;
        }
        if (z == -1)
            ans = ans * k % mod;
    }
    cout << ans;
}
