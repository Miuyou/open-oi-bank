#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], d[N], que[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i])
            d[i] = -1;
        else
            que[r++] = i;
    }
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
        {
            if (d[y] != -1)
                continue;
            if (!--a[y])
            {
                d[y] = d[x] + 1;
                que[r++] = y;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", d[i], i == n ? '\n' : ' ');
}
