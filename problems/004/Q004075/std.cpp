#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N], pos[N], a[N], cnt[N], u[N], d[N];
priority_queue<int, vector<int>, greater<int>> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &p[i]);
        pos[p[i]] = i;
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        scanf("%d", &a[i]);
        cnt[a[i]]++;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!cnt[i])
            q.push(pos[i]);
    }
    for (int i = 1; i <= n - 2; ++i)
    {
        u[i] = p[q.top()];
        q.pop();
        if (!--cnt[a[i]])
            q.push(pos[a[i]]);
    }
    d[p[q.top()]] = 1;
    for (int i = n - 2; i >= 1; --i)
        d[u[i]] = d[a[i]] + 1;
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i]);
}
