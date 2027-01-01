#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const int mod = 1000000007;
const long long inf = 1LL << 60;
long long f[N];
int g[N];
int main()
{
    int n, t;
    cin >> n >> t;
    fill(f + 1, f + t + 1, inf);
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int v;
        long long c;
        cin >> c >> v;
        for (int j = t; j >= v; --j)
        {
            if (f[j - v] == inf)
                continue;
            long long w = f[j - v] + c;
            int cnt = g[j - v];
            if (w < f[j])
            {
                f[j] = w;
                g[j] = cnt;
            }
            else if (w == f[j])
                g[j] = (g[j] + cnt) % mod;
        }
    }
    if (f[t] == inf)
        cout << "-1 0";
    else
        cout << f[t] << " " << g[t];
}
