#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], d[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> d[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = a[i] + f[i + 1];
        if (i + d[i] <= n + 1)
            f[i] = min(f[i], f[i + d[i]]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << f[i];
    }
}
