#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 300010;
int n, m;

int d[N];
vector<int> v[N];
priority_queue<int, vector<int>, greater<int>> q;

int a[M], b[M], p[N], r[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        cin >> k >> a[i] >> b[i];
        if (k)
        {
            v[a[i]].push_back(b[i]);
            d[b[i]]++;
        }
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    for (int i = 1; i <= n; ++i)
    {
        if (q.empty())
        {
            puts("NO");
            return 0;
        }
        int x = q.top();
        q.pop();
        p[i] = x;
        r[x] = i;
        for (int y : v[x])
            if (!--d[y])
                q.push(y);
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
    for (int i = 1; i <= m; ++i)
        printf("%d ", r[a[i]] < r[b[i]]);
}
