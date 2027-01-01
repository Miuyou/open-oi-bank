#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int deg[N];
char s[N], t[N];
void add(int x, int y)
{
    v[x].push_back(y);
    deg[y]++;
}
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1) >> (t + 1);
    for (int i = 1; i <= m; ++i)
    {
        int x, a, y, b;
        scanf("%d%d%d%d", &x, &a, &y, &b);
        if (x == y || s[x] == t[x] || s[y] == t[y])
            continue;
        if (t[x] - '0' == a && s[y] - '0' == b)
            add(y, x);
        if (s[x] - '0' == a && t[y] - '0' == b)
            add(x, y);
    }
    priority_queue<int, vector<int>, greater<int>> q;
    int tot = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == t[i])
            continue;
        tot++;
        if (!deg[i])
            q.push(i);
    }
    vector<int> ans;
    while (!q.empty())
    {
        int x = q.top();
        q.pop();
        ans.push_back(x);
        for (int y : v[x])
        {
            if (--deg[y] == 0)
                q.push(y);
        }
    }
    if ((int)ans.size() != tot)
    {
        cout << -1;
        return 0;
    }
    cout << tot;
    for (int x : ans)
        printf(" %d", x);
}
