#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int b[N], d[N], que[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        if (!b[i])
            que[r++] = i;
        else
            d[i] = -1;
    }
    while (m--)
    {
        int u, y;
        scanf("%d%d", &u, &y);
        v[u].push_back(y);
    }
    while (l < r)
    {
        int x = que[l++];
        for (int y : v[x])
        {
            if (d[y] != -1)
                continue;
            if (!--b[y])
            {
                d[y] = d[x] + 1;
                que[r++] = y;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", d[i], i == n ? '\n' : ' ');
}
