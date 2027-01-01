#include <bits/stdc++.h>
using namespace std;
int last[1000010], q[200010];
long long v[200010];
int main()
{
    int n, l = 1, h = 1, t = 0;
    long long f = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int c, k;
        cin >> c >> k;
        while (k--)
        {
            int x;
            cin >> x;
            if (last[x] < i)
                l = max(l, last[x] + 1);
            last[x] = i;
        }
        v[i] = f + c;
        while (h <= t && q[h] < l)
            ++h;
        while (h <= t && v[q[t]] >= v[i])
            --t;
        q[++t] = i;
        f = v[q[h]];
    }
    cout << f;
}
