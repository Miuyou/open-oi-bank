#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int a[N], pos[N], u[N], v[N];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        a[i] = i;
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        cin >> l >> r;
        u[i] = a[l];
        v[i] = a[r];
        swap(a[l], a[r]);
    }
    int base = 0;
    for (int i = 1; i <= n; ++i)
    {
        pos[a[i]] = i;
        base += a[i] == i;
    }
    for (int i = 1; i <= q; ++i)
    {
        int x = u[i], y = v[i];
        int ans = base - (pos[x] == x) - (pos[y] == y);
        ans += (pos[x] == y) + (pos[y] == x);
        cout << ans << '\n';
    }
}
