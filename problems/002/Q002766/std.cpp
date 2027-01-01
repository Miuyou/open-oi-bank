#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], w[N], order[N];
int a[N], d[N], in[N], ans[N];
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n, g, m, cnt = 0;
    cin >> n >> g >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (a[x] == a[y])
        {
            v[x].push_back(y);
            d[y]++;
        }
        else
        {
            w[a[x]].push_back(a[y]);
            in[a[y]]++;
        }
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    while (!q.empty())
    {
        int x = q.top();
        q.pop();
        order[a[x]].push_back(x);
        cnt++;
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    if (cnt < n)
    {
        cout << -1;
        return 0;
    }
    cnt = 0;
    for (int i = 1; i <= g; ++i)
        if (!in[i])
            q.push(order[i][0]);
    while (!q.empty())
    {
        int x = a[q.top()];
        q.pop();
        for (int i : order[x])
            ans[++cnt] = i;
        for (int y : w[x])
            if (!--in[y])
                q.push(order[y][0]);
    }
    if (cnt < n)
        cout << -1;
    else
        for (int i = 1; i <= n; ++i)
            printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
