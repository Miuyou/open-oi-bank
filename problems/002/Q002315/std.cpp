#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int d[N], f[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int t, h;
        cin >> t >> h;
        int x = h - t;
        int k = lower_bound(d + 1, d + m + 1, x) - d;
        d[k] = x;
        f[i] = k;
        m = max(m, k);
    }
    cout << m << '\n';
    for (int i = 1; i <= n; ++i)
        printf("%d%c", f[i], i == n ? '\n' : ' ');
}
