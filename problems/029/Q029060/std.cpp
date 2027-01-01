#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], cnt[N], l[N], r[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> cnt[i] >> l[i] >> r[i];
    while (q--)
    {
        int u, h, x;
        cin >> u >> h >> x;
        int p = u, lo = 0, hi = 0;
        for (int i = 0; i < h && p; ++i)
        {
            if (a[p] < x)
            {
                lo = p;
                p = r[p];
            }
            else
                p = l[p];
        }
        p = u;
        for (int i = 0; i < h && p; ++i)
        {
            if (a[p] > x)
            {
                hi = p;
                p = l[p];
            }
            else
                p = r[p];
        }
        cout << a[lo] << " " << cnt[lo] << " " << a[hi] << " " << cnt[hi] << "\n";
    }
}
