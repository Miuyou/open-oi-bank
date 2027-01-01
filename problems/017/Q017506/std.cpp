#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
int m, h, f[N], x[N], y[N], v[N];
int pos(int i)
{
    return (i - h + m) % m;
}
int main()
{
    int n, s;
    cin >> n >> m >> s;
    f[s] = 1;
    while (n--)
    {
        int d, k;
        cin >> d >> k;
        for (int i = 1; i <= k; ++i)
        {
            cin >> x[i] >> y[i];
            v[i] = f[pos(x[i])];
        }
        for (int i = 1; i <= k; ++i)
            f[pos(x[i])] = 0;
        h = (h + d) % m;
        for (int i = 1; i <= k; ++i)
        {
            int j = pos(y[i]);
            f[j] = (f[j] + v[i]) % mod;
        }
    }
    for (int i = 0; i < m; ++i)
        cout << f[pos(i)] << (i + 1 == m ? '\n' : ' ');
}
