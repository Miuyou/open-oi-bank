#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int a[N], d[N], p[N], q[N], id[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++p[a[i] + 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i];
        ++q[d[i] + 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        p[i] += p[i - 1];
        q[i] += q[i - 1];
    }
    for (int i = 1; i <= n; ++i)
        id[++q[d[i]]] = i;
    for (int i = 1; i <= n; ++i)
    {
        int j = id[i];
        b[++p[a[j]]] = j;
    }
    int delay = 0;
    for (int i = 1; i <= n; ++i)
        delay = max(delay, i - d[b[i]]);
    long long ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        int j = b[i], r = p[a[j]];
        ans = ans * (min(r, d[j] + delay) - i + 1) % mod;
    }
    cout << delay << " " << ans << "\n";
}
