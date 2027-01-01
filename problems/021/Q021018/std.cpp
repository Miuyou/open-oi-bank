#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], r[20][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    r[0][n + 1] = n;
    for (int i = n; i; --i)
    {
        if (i < n && a[i] == a[i + 1])
            r[0][i] = r[0][i + 1];
        else
            r[0][i] = i;
    }
    int h = 0;
    while (r[h][1] < n)
    {
        ++h;
        r[h][n + 1] = n;
        for (int i = 1; i <= n; ++i)
        {
            int t = r[h - 1][i];
            r[h][i] = t == n ? n : r[h - 1][t + 2];
        }
    }
    while (q--)
    {
        int l, y;
        cin >> l >> y;
        int i = 0;
        while (r[i][l] < y)
            ++i;
        cout << i << "\n";
    }
}
