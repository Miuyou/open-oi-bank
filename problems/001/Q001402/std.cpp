#include <bits/stdc++.h>
using namespace std;
int a[500010], w[500010];
int main()
{
    int n, x = 0, y = 0;
    long long p = 0, q = 0, sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> w[i];
        sum += w[i];
        long long t = w[i];
        if (p && a[i] == x)
            p += t;
        else if (q && a[i] == y)
            q += t;
        else
        {
            long long d = min(t, min(p, q));
            t -= d;
            p -= d;
            q -= d;
            if (!t)
                continue;
            if (!p)
            {
                x = a[i];
                p = t;
            }
            else
            {
                y = a[i];
                q = t;
            }
        }
    }
    long long u = 0, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == x)
            u += w[i];
        if (a[i] == y)
            v += w[i];
    }
    vector<int> ans;
    if (p && 3 * u > sum)
        ans.push_back(x);
    if (q && 3 * v > sum)
        ans.push_back(y);
    if (ans.size() == 2 && ans[0] > ans[1])
        swap(ans[0], ans[1]);
    cout << ans.size();
    for (int i : ans)
        cout << " " << i;
}
