#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

vector<int> v[N];
int d[N];
queue<int> q;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[y].push_back(x);
        ++d[x];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i] > 0);
}
