#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int n, s, a[N], p[N], d[N];
vector<int> v[N], b[N];
queue<int> q;
int main()
{
    cin >> n >> s;
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
        if (!p[i])
            for (int j = i; j <= m; j += i)
                if (!p[j])
                    p[j] = i;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int t = p[x];
            v[i].push_back(t);
            b[t].push_back(i);
            while (x % t == 0)
                x /= t;
        }
    }
    fill(d + 1, d + n + 1, -1);
    d[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int t : v[x])
        {
            for (int y : b[t])
                if (d[y] < 0)
                {
                    d[y] = d[x] + 1;
                    q.push(y);
                }
            b[t].clear();
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i]);
}
