#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, p[N];
long long a[N], f[N], g[N], s[N], b[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = n; i >= 1; --i)
    {
        g[i] = s[i];
        f[i] = s[i] + b[i];
        if (i == 1)
            break;
        int u = p[i];
        s[u] += f[i];
        b[u] = max(b[u], a[i] + g[i] - f[i]);
    }
    cout << f[1] << '\n';
}
