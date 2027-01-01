#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int d[N];
long long a[N], b[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        d[i] = a[i] - b[n - i + 1];
    for (int i = 1; i <= n; ++i)
    {
        a[i] += a[i - 1];
        b[i] += b[i - 1];
    }
    while (q--)
    {
        int l, r, s;
        cin >> l >> r >> s;
        int *p = d + l + 1;
        int u = lower_bound(p, d + r + 1, s) - p;
        int v = upper_bound(p, d + r + 1, s) - p;
        int x = l + u;
        cout << a[x] + b[n - x] - 1LL * s * x << " " << x << " " << v - u + 1 << "\n";
    }
}
