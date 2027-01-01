#include <bits/stdc++.h>
using namespace std;
int vis[1000010];
int main()
{
    int n, a, b, x = 0, y = 0;
    cin >> n >> a >> b;
    for (int i = 1; i <= a + b; ++i)
    {
        int t;
        scanf("%d", &t);
        vis[t] |= i <= a ? 1 : 2;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i] == 3)
            x++;
        if (vis[i])
            y++;
    }
    cout << x << " " << y << " " << n - y;
}
