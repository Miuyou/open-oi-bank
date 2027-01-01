#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N], b[N], c[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i] >> c[i];
        f[i] = f[i - 1] + abs(a[i] - b[i]);
        if (i > 1)
            f[i] = min(f[i], f[i - 2] + c[i - 1] + c[i] + abs(a[i] - b[i - 1]) + abs(a[i - 1] - b[i]));
    }
    cout << f[n];
}
