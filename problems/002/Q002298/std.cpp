#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
int main()
{
    int n, l = 0, r = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        int p = lower_bound(a + 1, a + l + 1, x) - a;
        int q = upper_bound(b + 1, b + r + 1, x) - b;
        a[p] = b[q] = x;
        l = max(l, p);
        r = max(r, q);
    }
    cout << l << " " << r;
}
