#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int p[5010], f[5010];
bool vis[5010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            int d = 0;
            for (int j = i; !vis[j]; j = p[j])
            {
                vis[j] = true;
                ++d;
            }
            for (int j = n; j >= d; --j)
                f[j] = (f[j] + f[j - d]) % mod;
        }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%d\n", f[k]);
    }
}
