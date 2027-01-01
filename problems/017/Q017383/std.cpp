#include <bits/stdc++.h>
using namespace std;
int p[200010];
int main()
{
    int n, c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    sort(p + 1, p + n + 1, greater<int>());
    long long s = 0, v = 0, ans = 0;
    int k = 0;
    for (int i = 1; i <= n; ++i)
    {
        v += p[i] * s - 100LL * c;
        s += p[i];
        if (v > ans)
        {
            ans = v;
            k = i;
        }
    }
    cout << ans << " " << k;
}
