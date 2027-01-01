#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N];

int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    while (q--)
    {
        int d, k;
        cin >> d >> k;
        int l = max(0, k - m), r = min(n, k);
        while (l < r)
        {
            int x = (l + r + 1) / 2, y = k - x;
            if (a[x] <= b[y + 1] + d)
                l = x;
            else
                r = x - 1;
        }
        int x = l, y = k - x;
        if (y == 0 || (x && a[x] > b[y] + d))
            cout << "A " << x << "\n";
        else
            cout << "B " << y << "\n";
    }
}
