#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int w[N], a[N], b[N];
long long c[N], t[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i] >> a[i] >> b[i];
    c[n] = 1;
    for (int i = n; i; --i)
    {
        if (a[i])
            c[a[i]] += c[i];
        if (b[i])
            c[b[i]] += c[i];
    }
    int ans = 1;
    long long save = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (!c[i])
            continue;
        t[i] = w[i] + t[a[i]] + t[b[i]];
        long long d = (c[i] - 1) * t[i];
        if (d > save)
        {
            save = d;
            ans = i;
        }
    }
    cout << ans << " " << t[n] - save;
}
