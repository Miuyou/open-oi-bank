#include <bits/stdc++.h>
using namespace std;
int a[200005];
int main()
{
    int m, n, ans = 0;
    cin >> m >> n;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        int x, y;
        cin >> op >> x;
        if (!a[x])
        {
            if (op == 'W')
                a[x] = 1;
            else
            {
                a[x] = 2;
                ++ans;
            }
        }
        if (op == 'M')
        {
            cin >> y;
            if (!a[y])
                a[y] = 1;
        }
    }
    cout << ans;
    for (int i = 1; i <= m; ++i)
        if (a[i] == 2)
            cout << ' ' << i;
}
