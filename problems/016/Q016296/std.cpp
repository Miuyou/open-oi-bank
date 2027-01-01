#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long l[N], r[N], s[N], d[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> l[i];
    for (int i = 1; i <= n; ++i)
        cin >> r[i];
    for (int i = 1; i <= n - k + 1; ++i)
        cin >> s[i];
    for (int i = k + 1; i <= n; ++i)
    {
        int j = (i - 1) % k + 1;
        d[i] = d[i - k] + s[i - k + 1] - s[i - k];
        l[j] = max(l[j], l[i] - d[i]);
        r[j] = min(r[j], r[i] - d[i]);
    }
    long long a = 0, b = 0;
    for (int i = 1; i <= k; ++i)
    {
        if (l[i] > r[i])
        {
            cout << -1;
            return 0;
        }
        a += l[i];
        b += r[i];
    }
    if (s[1] < a || s[1] > b)
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int j = (i - 1) % k + 1;
        cout << max(l[j], s[1] - b + r[j]) + d[i] << " ";
        cout << min(r[j], s[1] - a + l[j]) + d[i] << "\n";
    }
}
