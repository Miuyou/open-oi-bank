#include <bits/stdc++.h>
using namespace std;
const int H = 16, N = 1 << H;
int a[N + 1], pos[N + 1], win[N * 2], lost[H + 1];

int winner(int x, int y)
{
    if (!x)
        return y;
    if (!y)
        return x;
    if (a[x] != a[y])
        return a[x] > a[y] ? x : y;
    return min(x, y);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int m = 1;
    while (m < n)
        m *= 2;
    for (int i = m; i < m + n; ++i)
    {
        cin >> win[i];
        pos[win[i]] = i;
    }
    for (int i = m - 1; i >= 1; --i)
        win[i] = winner(win[2 * i], win[2 * i + 1]);
    for (int i = 1; i <= n; ++i)
    {
        int x = win[1], p = pos[x], cnt = 0;
        win[p] = 0;
        for (p /= 2; p; p /= 2)
        {
            int l = win[2 * p], r = win[2 * p + 1];
            win[p] = winner(l, r);
            if (l && r)
                lost[++cnt] = win[p] == l ? r : l;
        }
        cout << x << " " << cnt;
        for (int j = 1; j <= cnt; ++j)
            cout << " " << lost[j];
        cout << "\n";
    }
}
