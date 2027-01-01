#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
const long long inf = 1LL << 60;
vector<int> q[N];
int p[N], c[N], g[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        cin >> l >> r >> c[i];
        p[i] = i - l - 1;
        q[i + r].push_back(i);
    }
    g[0] = 1;
    for (int r = 1; r <= n; ++r)
    {
        f[r] = inf;
        for (int i : q[r])
        {
            int j = p[i];
            if (f[j] == inf)
                continue;
            long long t = f[j] + c[i];
            if (t < f[r])
                f[r] = t, g[r] = g[j];
            else if (t == f[r])
                g[r] = (g[r] + g[j]) % mod;
        }
    }
    if (f[n] == inf)
        cout << "-1 0";
    else
        cout << f[n] << " " << g[n];
}
