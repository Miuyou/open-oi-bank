#include <iostream>
using namespace std;

int n, a[105], rep[210];

int paper(int x, int change)
{
    for (int i = 1; i <= n; ++i)
    {
        if (change == 3 && i == n)
            break;
        int j = change == 2 ? n - i + 1 : i;
        if (a[j] < x || (change == 1 && a[j] == x))
            continue;
        if (a[j] == x)
            return 0;
        return a[j] - x + 1;
    }
    return -1;
}

int main()
{
    int u;
    cin >> n >> u;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];

    int h = 0, cnt = 0;
    for (int i = 1; i <= n && h < u; ++i)
    {
        if (a[i] <= h)
            continue;
        if (h + 1 < a[i])
            rep[++cnt] = h + 1;
        if (a[i] <= u)
            rep[++cnt] = a[i];
        h = a[i];
    }
    if (h < u)
        rep[++cnt] = h + 1;

    cout << cnt << '\n';
    for (int i = 1; i <= cnt; ++i)
    {
        int x = rep[i], y = paper(x, 0);
        cout << x << ' ' << y;
        for (int t = 1; t <= 3; ++t)
            cout << ' ' << (paper(x, t) != y);
        cout << '\n';
    }
    return 0;
}
