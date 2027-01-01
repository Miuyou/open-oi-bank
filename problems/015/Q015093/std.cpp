#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int l[N], r[N];
bool del[N];
long long a[N];
priority_queue<pair<long long, int>> q;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        l[i] = i - 1;
        r[i] = i + 1;
        q.push({a[i], i});
    }
    long long ans = 0;
    for (int k = 1; k <= (n + 1) / 2; ++k)
    {
        while (del[q.top().second])
            q.pop();
        int x = q.top().second;
        q.pop();
        ans += a[x];
        cout << ans << (k == (n + 1) / 2 ? '\n' : ' ');
        int u = l[x], v = r[x];
        if (u)
            del[u] = true;
        if (v <= n)
            del[v] = true;
        int p = u ? l[u] : 0, t = v <= n ? r[v] : n + 1;
        if (u && v <= n)
        {
            a[x] = a[u] + a[v] - a[x];
            l[x] = p;
            r[x] = t;
            r[p] = l[t] = x;
            q.push({a[x], x});
        }
        else
        {
            del[x] = true;
            r[p] = t;
            l[t] = p;
        }
    }
}
