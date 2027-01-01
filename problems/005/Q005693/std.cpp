#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, d[N], a[N];
vector<int> v[N];
queue<int> q;
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
        ++d[x];
        ++d[y];
    }
    for (int i = 1; i <= n; ++i)
        if (d[i] == 1)
            q.push(i);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        d[x] = 0;
        for (int y : v[x])
            if (d[y])
            {
                a[y] += a[x];
                if (--d[y] == 1)
                    q.push(y);
            }
    }
    long long ans = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            ans += sum * a[i];
            sum += a[i];
        }
    cout << ans;
}
