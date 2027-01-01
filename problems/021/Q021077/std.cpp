#include <bits/stdc++.h>
using namespace std;
const int N = 20010;
struct point
{
    long long x, y;
} a[N], b[N];
long long value(int i, int j)
{
    return (a[i + 1].x - a[i].x) * (b[j].y - a[i].y) - (a[i + 1].y - a[i].y) * (b[j].x - a[i].x);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i].x >> a[i].y;
    for (int i = 0; i < m; ++i)
        cin >> b[i].x >> b[i].y;
    a[n] = a[0];
    int j = 0;
    for (int k = 1; k < m; ++k)
        if (value(0, k) < value(0, j))
            j = k;
    for (int i = 0; i < n; ++i)
    {
        while (value(i, (j + 1) % m) <= value(i, j))
            j = (j + 1) % m;
        long long ans = value(i, j);
        int cnt = 1 + (value(i, (j + m - 1) % m) == ans);
        cout << ans << " " << cnt << "\n";
    }
}
