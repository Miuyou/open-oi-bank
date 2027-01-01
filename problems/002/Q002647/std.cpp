#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], m;
int dist(int x, int y)
{
    return (y - x + m) % m;
}
int main()
{
    int h, ans = 0;
    cin >> m >> h;
    for (int i = 0; i < m; ++i)
        scanf("%d", &a[i]);
    a[h] = -1;
    for (int i = (h + 1) % m; a[i] != -1; i = (i + 1) % m)
    {
        int p = a[i] % m;
        if (dist(p, h) < dist(p, i))
        {
            a[h] = a[i];
            a[i] = -1;
            h = i;
            ans++;
        }
    }
    cout << ans << "\n";
    for (int i = 0; i < m; ++i)
        printf("%d%c", a[i], i == m - 1 ? '\n' : ' ');
}
