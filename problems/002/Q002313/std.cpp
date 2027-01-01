#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int n, d, a[N], f[N], g[N], t[N], cnt[N];
void work(int s, int b[])
{
    int m = 0;
    for (int i = s > 0 ? 1 : n; i >= 1 && i <= n; i += s)
    {
        int x = s * a[i];
        int k = upper_bound(t + 1, t + m + 1, x - d) - t;
        b[i] = k;
        if (k > m)
            t[++m] = x;
        else
            t[k] = min(t[k], x);
    }
}
int main()
{
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    work(1, f);
    work(-1, g);
    int l = *max_element(f + 1, f + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] + g[i] - 1 == l)
            ++cnt[f[i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] + g[i] - 1 != l)
            putchar('0');
        else
            putchar(cnt[f[i]] == 1 ? '2' : '1');
    }
}
