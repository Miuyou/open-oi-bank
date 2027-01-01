#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, d[N], a[N];
vector<int> v[N];
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    bool multi = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (q.empty())
        {
            puts("NO");
            return 0;
        }
        if (q.size() > 1)
            multi = 1;
        int x = q.top();
        q.pop();
        a[i] = x;
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    puts(multi ? "MANY" : "ONE");
    for (int i = 1; i <= n; ++i)
        printf("%d ", a[i]);
}
