#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
int a[200010], v[200010], ans[200010];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        if (!ans[i])
        {
            int l = 0, x = i;
            do
            {
                v[l++] = x;
                x = a[x];
            } while (x != i);
            int d = power(2, k, l);
            for (int j = 0; j < l; ++j)
                ans[v[j]] = v[(j + d) % l];
        }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
