#include <bits/stdc++.h>
using namespace std;
int a[200010], f[200010];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i < n; ++i)
        f[i] = f[i - 1] + (a[i] > a[i - 1] && a[i] > a[i + 1]);
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        printf("%d\n", r - l < 2 ? 0 : f[r - 1] - f[l]);
    }
}
