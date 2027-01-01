#include <bits/stdc++.h>
using namespace std;
const int N = 6010, A = 100000;
int a[N], c[2 * A + 1];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int j = 1; j < n; ++j)
    {
        ++c[a[j] + A];
        for (int k = j + 1; k <= n; ++k)
        {
            int x = 2 * a[k] - a[j];
            if (-A <= x && x <= A)
                ans += c[x + A];
        }
    }
    cout << ans;
}
