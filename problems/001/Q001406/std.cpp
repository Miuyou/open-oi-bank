#include <bits/stdc++.h>
using namespace std;
int a[200010];
map<long long, int> cnt;
int main()
{
    int n, l = 1;
    long long k, s = 0, t = 0;
    cin >> n >> k;
    cnt[0] = 1;
    for (int r = 1; r <= n; ++r)
    {
        cin >> a[r];
        t += a[r];
        s += a[r];
        while (l <= r && s > k)
            s -= a[l++];
        int x = s == k, y = cnt[t - k];
        if (x != y)
        {
            cout << r << " " << x << " " << y;
            return 0;
        }
        cnt[t]++;
    }
    cout << 0;
}
