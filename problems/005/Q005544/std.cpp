#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, p[N], d[N], q[N], r;
void build()
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    for (int i = 1; i <= r; ++i)
    {
        int x = p[q[i]];
        if (!--d[x])
            q[++r] = x;
    }
}

const int mod = 998244353;
int f[N];
int main()
{
    cin >> n;
    build();
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        f[i] = f[i - 1] * 2 % mod;
    long long ans = f[r];
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            int t = 0;
            for (int x = i; d[x]; x = p[x])
            {
                d[x] = 0;
                t++;
            }
            if (t == 1)
            {
                puts("0");
                return 0;
            }
            ans = ans * (f[t] + mod - 2) % mod;
        }
    cout << ans;
}
