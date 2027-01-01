#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], pos[N], id[N], tmp[N], ans;

bool work(int l, int r)
{
    if (l == r)
        return 1;
    int m = (l + r) / 2;
    if (!work(l, m) || !work(m + 1, r))
        return 0;
    int i = l, j = m + 1, t = l, dir = 0;
    while (i <= m && j <= r)
    {
        int x = id[i], y = id[j];
        bool left = pos[x] < pos[y];
        if (a[x] == a[y])
        {
            int d = left ? -1 : 1;
            if (dir && dir != d)
                return 0;
            dir = d;
        }
        if (left)
            tmp[t++] = id[i++];
        else
            tmp[t++] = id[j++];
    }
    while (i <= m)
        tmp[t++] = id[i++];
    while (j <= r)
        tmp[t++] = id[j++];
    for (i = l; i <= r; ++i)
        id[i] = tmp[i];
    if (dir == 1)
        ++ans;
    return 1;
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        id[i] = i;
    }
    int last = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
        if (a[x] < last)
        {
            cout << -1;
            return 0;
        }
        last = a[x];
    }
    if (work(1, n))
        cout << ans;
    else
        cout << -1;
}
