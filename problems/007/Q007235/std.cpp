#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, p[N];
long long a[N], f[N], b[N], c[N], ans = LLONG_MIN;
void solve()
{
    cin >> n;
    fill(b, b + n + 1, 0);
    fill(c, c + n + 1, 0);
    ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = a[i] + b[i];
        ans = max(ans, a[i] + b[i] + c[i]);
        if (i == 1)
            break;
        int u = p[i];
        if (f[i] > b[u])
        {
            c[u] = b[u];
            b[u] = f[i];
        }
        else
            c[u] = max(c[u], f[i]);
    }
    cout << ans << '\n';
}
int main()
{
    int T;
    cin >> T;
    while (T--)
        solve();
}
