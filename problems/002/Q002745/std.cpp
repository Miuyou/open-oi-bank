#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int pos[N], d[N], que[N];
int main()
{
    int n, m, l = 0, r = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
    }
    int ans = n;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (pos[x] > pos[y])
            ans = min(ans, pos[y] - 1);
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
            if (!--d[y])
                que[r++] = y;
    }
    cout << (r == n ? ans : -1);
}
