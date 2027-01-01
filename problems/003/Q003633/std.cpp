#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N];
long long a[N];
vector<int> v[N];
queue<int> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        d[x]++;
        d[y]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        d[x] = 0;
        for (int y : v[x])
        {
            if (!d[y])
                continue;
            a[y] = max(a[y], a[x] + 1);
            if (--d[y] == 1)
                q.push(y);
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", d[i] ? 0LL : a[i], i == n ? '\n' : ' ');
}
