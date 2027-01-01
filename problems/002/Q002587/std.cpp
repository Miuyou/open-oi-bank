#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], b[N], p[N], c[N], m;
void add(int x, int v)
{
    for (int i = x; i <= m; i += i & -i)
        c[i] += v;
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    int n, l, r, k;
    cin >> n >> l >> r >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
        p[i] = lower_bound(b + 1, b + m + 1, a[i]) - b;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i > l)
            add(p[i - l], 1);
        if (i > r + 1)
            add(p[i - r - 1], -1);
        int x = lower_bound(b + 1, b + m + 1, a[i] - k) - b - 1;
        int y = upper_bound(b + 1, b + m + 1, a[i] + k) - b - 1;
        ans += sum(y) - sum(x);
    }
    cout << ans;
}
