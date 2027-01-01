#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 1000000007;
int f[N], g[N];
bool ban[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x;
        scanf("%d", &x);
        ban[x] = 1;
    }
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = f[i - 1];
        g[i] = g[i - 1];
        if (i > 1 && !ban[i - 1])
        {
            f[i] = (f[i] + f[i - 2]) % mod;
            g[i] = (1LL * g[i] + g[i - 2] + f[i - 2]) % mod;
        }
    }
    cout << f[n] << " " << g[n];
}
