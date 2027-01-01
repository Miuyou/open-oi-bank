#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], c[N], p[N], q[N];
long long f[N];
int main()
{
    int n, d;
    long long b;
    cin >> n >> b >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> c[i];
    int l = 1, u = 1, v = 0, x = 1, y = 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] > b)
        {
            cout << -1;
            return 0;
        }
        sum += a[i];
        while (u <= v && a[p[v]] <= a[i])
            --v;
        while (x <= y && a[q[y]] >= a[i])
            --y;
        p[++v] = q[++y] = i;
        while (sum > b || a[p[u]] - a[q[x]] > d)
        {
            if (p[u] == l)
                ++u;
            if (q[x] == l)
                ++x;
            sum -= a[l++];
        }
        f[i] = f[l - 1] + c[i];
    }
    cout << f[n];
}
