#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    while (m--)
    {
        int l, r, x;
        cin >> l >> r >> x;
        int *b = a + l, *e = a + r + 1;
        int *p = lower_bound(b, e, x, greater<int>());
        int v;
        if (p == e || (p != b && p[-1] - x <= x - *p))
            v = p[-1];
        else
            v = *p;
        cout << lower_bound(b, e, v, greater<int>()) - a << "\n";
    }
}
