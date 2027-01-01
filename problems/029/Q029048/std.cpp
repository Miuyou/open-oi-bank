#include <bits/stdc++.h>
using namespace std;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        int t, a[2], i, j, k;
        cin >> t >> a[0] >> a[1] >> i >> j >> k;
        int u = a[i], v = a[j];
        if (t == 2 && i == j)
        {
            cout << "UB\n";
            continue;
        }
        int l, r;
        if (t == 1)
            l = r = v + (i == j);
        else if (i != j)
            l = r = t == 4 ? u + v : u - v;
        else if (t == 3)
        {
            l = -1;
            r = k;
        }
        else
        {
            l = 2 * u + k;
            r = 2 * u + 1;
        }
        if (l == r)
            cout << 1 << " " << l << "\n";
        else
            cout << 2 << " " << l << " " << r << "\n";
    }
}
