#include <bits/stdc++.h>
using namespace std;
const int N = 3005;
const int mod = 1000000007;
int l[N], r[N], f[N][2], g[N];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 2; i <= n; ++i)
    {
        int p;
        cin >> p;
        v[p].push_back(i);
    }
    for (int x = n; x >= 1; --x)
    {
        int t = 0;
        g[0] = 1;
        for (int y : v[x])
        {
            g[++t] = 0;
            for (int j = t; j >= 0; --j)
            {
                long long s = 1LL * g[j] * f[y][1];
                if (j)
                    s += 1LL * g[j - 1] * f[y][0];
                g[j] = s % mod;
            }
        }
        for (int b = 0; b <= 1; ++b)
        {
            for (int j = 0; j <= t; ++j)
            {
                if (l[x] <= j + b && j + b <= r[x])
                    f[x][b] = (f[x][b] + g[j]) % mod;
            }
        }
    }
    cout << f[1][0];
}
