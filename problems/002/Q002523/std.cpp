#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n, k;
    long long s;
    cin >> n >> k >> s;
    s -= 1LL * k * (k + 1) / 2;
    if (s < 0 || s > 1LL * (n - k) * k)
    {
        cout << -1;
        return 0;
    }
    for (int i = k; i >= 1; --i)
    {
        int t = min(s, 1LL * (n - k));
        a[i] = i + t;
        s -= t;
    }
    for (int i = 1; i <= k; ++i)
        cout << a[i] << (i == k ? '\n' : ' ');
}
