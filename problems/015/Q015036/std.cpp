#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int to[N][2], c[N], w[N], x[2 * N], b[2 * N], pos[N][2];
long long s[2 * N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> to[i][0] >> to[i][1] >> c[i] >> w[i];
        pos[i][0] = pos[i][1] = -1;
    }
    int t = 0;
    x[0] = 1;
    while (pos[x[t]][b[t]] < 0)
    {
        int i = x[t];
        pos[i][b[t]] = t;
        x[t + 1] = to[i][b[t]];
        b[t + 1] = b[t] ^ c[i];
        s[t + 1] = (s[t] + w[i]) % mod;
        ++t;
    }
    int p = pos[x[t]][b[t]], d = t - p;
    long long cost = (s[t] - s[p] + mod) % mod;
    while (q--)
    {
        long long k, u = 0;
        cin >> k;
        if (k >= p)
        {
            u = (k - p) / d;
            k = p + (k - p) % d;
        }
        cout << x[k] << " " << b[k] << " " << (s[k] + u % mod * cost) % mod << "\n";
    }
}
