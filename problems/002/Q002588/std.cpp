#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], b[N], c[N], f[N];
int get(int x)
{
    int p = upper_bound(b + 1, b + n + 1, x) - b - 1;
    int s = 0;
    for (int i = p; i; i -= i & -i)
        s += c[i];
    return s;
}
void add(int x)
{
    int p = lower_bound(b + 1, b + n + 1, x) - b;
    for (int i = p; i <= n; i += i & -i)
        c[i]++;
}
int main()
{
    int l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        f[i] = get(a[i] - l);
        add(a[i]);
    }
    memset(c, 0, sizeof(c));
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        ans += 1LL * f[i] * (get(a[i] + r) - get(a[i] - r - 1));
        add(a[i]);
    }
    cout << ans;
}
