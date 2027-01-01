#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N];
long long f[N];
vector<int> v[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = n; x >= 1; --x)
    {
        long long g[2] = {1, 0};
        for (int y : v[x])
        {
            long long t = (g[0] + g[1] * f[y]) % mod;
            g[1] = (g[1] + g[0] * f[y]) % mod;
            g[0] = t;
        }
        f[x] = g[1 - a[x]];
        ans = (ans + g[a[x]]) % mod;
    }
    cout << ans;
}
