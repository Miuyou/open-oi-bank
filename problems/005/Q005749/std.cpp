#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, d[N], a[N];
vector<int> v[N];
set<pair<int, int>> e;
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    scanf("%d", &n);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        ++d[x];
        ++d[y];
        e.insert(minmax(x, y));
    }
    for (int i = 1; i <= n; ++i)
        if (d[i] == 1)
            q.push(i);
    for (int i = 1; i <= n - 2; ++i)
    {
        int x = q.top();
        q.pop();
        d[x] = 0;
        for (int y : v[x])
            if (d[y])
            {
                a[i] = y;
                if (--d[y] == 1)
                    q.push(y);
                break;
            }
    }
    while (!q.empty())
        q.pop();
    for (int i = 1; i <= n; ++i)
        d[i] = 1;
    for (int i = 1; i <= n - 2; ++i)
        ++d[a[i]];
    for (int i = 1; i <= n; ++i)
        if (d[i] == 1)
            q.push(i);
    for (int i = n - 2; i; --i)
    {
        int x = q.top(), y = a[i];
        q.pop();
        e.erase(minmax(x, y));
        if (--d[y] == 1)
            q.push(y);
    }
    int x = q.top();
    q.pop();
    e.erase(minmax(x, q.top()));
    cout << e.size();
}
