#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int d[N], p[N], pos[N], ans[N];
priority_queue<int> q;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        pos[p[i]] = i;
    }
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[y].push_back(x);
        d[x]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(pos[i]);
    for (int i = n; i; --i)
    {
        if (q.empty())
        {
            cout << -1;
            return 0;
        }
        int x = p[q.top()];
        q.pop();
        ans[x] = i;
        for (int y : v[x])
            if (!--d[y])
                q.push(pos[y]);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
