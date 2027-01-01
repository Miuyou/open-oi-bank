#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
string a[10], b[10];
int c[128], d[128], p[10];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        cin >> b[i];
    long long ways = 1;
    for (int j = 0; j < m; ++j)
    {
        int x = 0;
        for (int i = 0; i < n; ++i)
            x = x * 2 + b[i][j] - '0';
        ways = ways * (++c[x]) % mod;
    }
    int ans = 0;
    iota(p, p + n, 0);
    do
    {
        fill(d, d + (1 << n), 0);
        for (int j = 0; j < m; ++j)
        {
            int x = 0;
            for (int i = 0; i < n; ++i)
                x = x * 2 + a[p[i]][j] - '0';
            ++d[x];
        }
        if (equal(c, c + (1 << n), d))
            ++ans;
    } while (next_permutation(p, p + n));
    cout << ans * ways % mod << "\n";
}
