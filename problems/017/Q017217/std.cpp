#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], u[N], d[N];
long long s[N], f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i <= n; ++i)
        cin >> u[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = n; i > 1; --i)
    {
        s[p[i]] += s[i];
        f[1] += s[i] * d[i];
    }
    for (int i = 2; i <= n; ++i)
        f[i] = f[p[i]] - s[i] * d[i] + (s[1] - s[i]) * u[i];
    for (int i = 1; i <= n; ++i)
        cout << f[i] << " ";
}
