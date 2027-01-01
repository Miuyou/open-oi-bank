#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, p[N];
long long a[N], f[N], s[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2; i <= n; ++i)
        cin >> p[i];
    for (int i = n; i >= 1; --i)
    {
        f[i] = max(a[i], s[i]);
        if (i > 1)
            s[p[i]] += f[i];
    }
    cout << f[1] << '\n';
}
