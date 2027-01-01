#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m;

int d[N];
vector<int> v[N];
queue<int> q;
int p[N], a[N], b[N], cnt[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        ++d[y];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    a[1] = 1;
    b[n] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x = q.front();
        q.pop();
        p[i] = x;
        for (int y : v[x])
        {
            if (a[x])
                a[y] = max(a[y], a[x] + 1);
            if (!--d[y])
                q.push(y);
        }
    }
    if (!a[n])
    {
        puts("-1");
        return 0;
    }
    for (int i = n; i; --i)
    {
        int x = p[i];
        for (int y : v[x])
            if (b[y])
                b[x] = max(b[x], b[y] + 1);
        if (a[x] && b[x] && a[x] + b[x] - 1 == a[n])
            cnt[a[x]]++;
    }
    cout << a[n] << " " << count(cnt + 1, cnt + a[n] + 1, 1);
}
