#include <bits/stdc++.h>
using namespace std;
int p[200010], d[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 0, x; i < n; ++i)
    {
        cin >> x;
        d[x] = i;
    }
    for (int i = 2; i <= n; ++i)
        if (d[i] <= d[p[i]])
        {
            cout << -1;
            return 0;
        }
    cout << 0;
    for (int i = 2; i <= n; ++i)
        cout << ' ' << d[i] - d[p[i]];
}
