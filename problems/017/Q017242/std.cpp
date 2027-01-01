#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], b[N], c[N];
long long s[N], t[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    long long ans = 0;
    for (int x = n; x >= 1; --x)
    {
        t[x] += abs(s[x]);
        ans += (t[x] + b[x] - 1) / b[x] * c[x];
        if (x > 1)
        {
            s[p[x]] += s[x];
            t[p[x]] += abs(s[x]);
        }
    }
    cout << ans;
}
