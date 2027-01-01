#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, p[N], d[N];
long long a[N], s[N], f[N], tot;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = a[i];
        tot += a[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        d[i] = d[p[i]] + 1;
    }
    for (int i = 1; i <= n; ++i)
        f[1] += a[i] * d[i];
    for (int i = n; i > 1; --i)
        s[p[i]] += s[i];
    for (int i = 2; i <= n; ++i)
        f[i] = f[p[i]] + tot - 2 * s[i];
    for (int i = 1; i <= n; ++i)
        cout << f[i] << (i == n ? '\n' : ' ');
}
