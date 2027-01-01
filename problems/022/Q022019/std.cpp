#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], q[N], cnt[N];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    int h = 1, t = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        while (h <= t && q[h] <= i - d)
            ++h;
        while (h <= t && a[q[t]] <= a[i])
            --t;
        q[++t] = i;
        if (i >= d)
            ++cnt[a[q[h]]];
    }
    int total = n - d + 1;
    for (int v = 1; v <= m; ++v)
    {
        int g = gcd(total, cnt[v]);
        cout << cnt[v] / g << " " << total / g << "\n";
    }
}
