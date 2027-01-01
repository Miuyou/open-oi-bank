#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const long long inf = 1LL << 60;
int a[N], l[N], r[N];
long long f[N];
bool ok(int i, int x)
{
    return l[i] <= x && x <= r[i];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
    {
        f[i] = ok(i, a[i]) ? f[i - 1] : inf;
        if (i == 1)
            continue;
        int c;
        cin >> c;
        if (ok(i, a[i - 1]) && ok(i - 1, a[i]) && f[i - 2] != inf)
            f[i] = min(f[i], f[i - 2] + c);
    }
    cout << (f[n] == inf ? -1 : f[n]);
}
