#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N];
long long x[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i < n; ++i)
    {
        cin >> a[i] >> b[i];
        x[i + 1] = min(x[i + 1], x[i] + b[i]);
    }
    for (int i = n - 1; i >= 1; --i)
        x[i] = min(x[i], x[i + 1] + a[i]);
    for (int i = 1; i <= n; ++i)
        x[i] += x[i - 1];
    bool ok = 1;
    while (m--)
    {
        int l, r;
        long long s;
        cin >> l >> r >> s;
        if (x[r] - x[l - 1] < s)
            ok = 0;
    }
    cout << (ok ? x[n] : -1);
}
