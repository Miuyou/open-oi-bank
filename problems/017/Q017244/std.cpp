#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N], b[N], c[N];
int main()
{
    int n, s, t;
    cin >> n >> s >> t;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    ++c[s];
    ++c[t];
    long long ans = 0;
    for (int i = n; i > 1; --i)
    {
        if (b[i] % 2 != c[i] % 2)
            ++b[i];
        ans += 1LL * b[i] * w[i];
        c[p[i]] += c[i];
    }
    cout << ans;
}
