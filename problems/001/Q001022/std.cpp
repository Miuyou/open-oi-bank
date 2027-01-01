#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int p[3005], a[3005];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> p[i] >> a[i];
    for (int i = n; i >= 2; --i)
        a[p[i]] = (a[p[i]] + a[i]) % mod;
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int v = a[x];
        while (y)
        {
            a[y] = (a[y] + v) % mod;
            y = p[y];
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
