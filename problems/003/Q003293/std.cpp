#include <bits/stdc++.h>
using namespace std;
const int N = 910;
int a[N];
long long c[N], f[N];
int main()
{
    int n;
    long long s = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> c[i];
        a[i + n] = a[i];
        c[i + n] = c[i];
        s += c[i];
    }
    for (int l = 1; l <= n; ++l)
    {
        for (int i = l; i < l + n; ++i)
        {
            f[i] = c[i];
            for (int j = l; j < i; ++j)
            {
                if (a[j] <= a[i])
                    f[i] = max(f[i], f[j] + c[i]);
            }
            ans = max(ans, f[i]);
        }
    }
    cout << s - ans;
}
