#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], b[N];
long long s[N], f[N];
int main()
{
    int n, x, y;
    cin >> n >> x >> y;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d >> a[i] >> b[i];
        s[i] = s[i - 1] + d;
    }
    int u = n + 1, v = n + 1;
    for (int i = n; i >= 1; --i)
    {
        while (s[u - 1] > s[i - 1] + x)
            --u;
        while (s[v - 1] > s[i - 1] + y)
            --v;
        f[i] = min(f[u] + a[i], f[v] + b[i]);
    }
    cout << f[1];
}
