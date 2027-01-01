#include <bits/stdc++.h>
using namespace std;
int a[1000010], t;
void put(int l, int r)
{
    if (l > r)
        return;
    int m = (l + r) / 2;
    a[++t] = m;
    put(l, m - 1);
    for (int i = m + 1; i <= r; ++i)
        a[++t] = i;
}
int main()
{
    int n, h, s = 0;
    cin >> n >> h;
    for (int i = 1; i <= h; ++i)
    {
        s = s * 2 + 1;
        if (s > n)
        {
            cout << -1;
            return 0;
        }
    }
    for (int i = 1; i <= n - s; ++i)
        a[++t] = i;
    put(n - s + 1, n);
    for (int i = 1; i <= n; ++i)
        cout << a[i] << " ";
}
