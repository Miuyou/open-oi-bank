#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N];
int r[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    r[n - 1] = n - 1;
    for (int i = n - 2; i; --i)
        r[i] = s[i] >= s[r[i + 1]] ? i : r[i + 1];
    int l = 1, x = 0, y = 0, z = 0;
    long long ans = LLONG_MIN;
    for (int j = 2; j <= n - 2; ++j)
    {
        if (s[j - 1] > s[l])
            l = j - 1;
        int k = r[j + 1];
        long long v = 2 * (s[l] - s[j] + s[k]) - s[n];
        if (v > ans || (v == ans && tie(l, j, k) < tie(x, y, z)))
        {
            ans = v;
            x = l;
            y = j;
            z = k;
        }
    }
    cout << ans << " " << x << " " << y << " " << z;
}
