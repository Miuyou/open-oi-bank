#include <bits/stdc++.h>
using namespace std;
int p[3005];
int main()
{
    int n, q, ans = 0;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int u = y;
        while (u && u != x)
            u = p[u];
        if (u == x)
            ++ans;
        else
            p[x] = y;
    }
    cout << ans << '\n';
    for (int i = 2; i <= n; ++i)
        cout << p[i] << (i == n ? '\n' : ' ');
}
