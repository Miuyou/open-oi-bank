#include <bits/stdc++.h>
using namespace std;
int ok[200005], fail[200005];
long long gain[200005];
int combine(int a, int b)
{
    if (!a)
        return b;
    if (!b || a == b)
        return a;
    return -1;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> ok[i];
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, k, d, p = 0;
        cin >> w >> k >> d;
        while (k--)
        {
            int x;
            cin >> x;
            if (!ok[x])
                p = combine(p, x);
        }
        while (d--)
        {
            int x;
            cin >> x;
            p = combine(p, fail[x]);
        }
        fail[i] = p;
        if (!p)
            sum += w;
        if (p > 0)
            gain[p] += w;
    }
    int ans = 0;
    for (int i = 1; i <= m; ++i)
        if (gain[i] > gain[ans])
            ans = i;
    cout << sum + gain[ans] << ' ' << ans;
}
