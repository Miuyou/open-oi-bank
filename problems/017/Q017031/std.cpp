#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 998244353;
int u[4 * N], v[4 * N];
int main()
{
    int n;
    cin >> n;
    int f = 1, g = 1;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        int x = a - i + 2 * n, y = a + i + 2 * n;
        int p = u[x], q = v[y];
        u[x] = (u[x] + g) % mod;
        v[y] = (v[y] + f) % mod;
        f = p, g = q;
    }
    cout << (f + g) % mod;
}
