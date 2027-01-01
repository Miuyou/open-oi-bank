#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int q, n = 0;
    cin >> q;
    while (q--)
    {
        int t, x;
        cin >> t >> x;
        if (t == 1)
            a[++n] = x;
        if (t == 2)
            cout << (x <= n ? a[n - x + 1] : -1) << "\n";
        if (t == 3)
            n = max(0, n - x);
    }
}
