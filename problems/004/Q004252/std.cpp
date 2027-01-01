#include <bits/stdc++.h>
using namespace std;
int mod, a[1005], b[1005];
long long value(int f[], int n, long long x)
{
    long long s = 0;
    for (int i = n; i >= 0; --i)
        s = (s * x + f[i]) % mod;
    return s;
}
int main()
{
    int n, k, q;
    cin >> n >> k >> mod >> q;
    for (int i = 0; i <= n; ++i)
        cin >> a[i];
    for (int i = 0; i <= k; ++i)
        cin >> b[i];
    while (q--)
    {
        int x;
        cin >> x;
        long long v = value(b, k, x);
        cout << value(a, n, x) * v % mod << " " << value(a, n, (x + v) % mod) << " " << value(a, n, v) << "\n";
    }
}
