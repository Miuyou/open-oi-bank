#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], p[N], f[N], nxt[N], pos[N];
long long b[N], c[N];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        f[i] = p[i];
        pos[i] = i;
    }
    k--;
    while (k)
    {
        if (k & 1)
        {
            for (int i = 1; i <= n; ++i)
                pos[i] = f[pos[i]];
        }
        k >>= 1;
        if (!k)
            break;
        for (int i = 1; i <= n; ++i)
            nxt[i] = f[f[i]];
        for (int i = 1; i <= n; ++i)
            f[i] = nxt[i];
    }
    for (int i = 1; i <= n; ++i)
        b[pos[i]] += a[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += b[i] * c[p[i]];
        c[p[i]] += b[i];
    }
    cout << ans;
}
