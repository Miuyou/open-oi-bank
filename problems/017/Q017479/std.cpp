#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long f[N], s[N];
int q[N];
int main()
{
    int n, k, d;
    long long b, c;
    cin >> n >> k >> d >> b >> c;
    int low = 0, l = 1, r = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        s[i] = s[i - 1] + x;
        if (i >= k && s[i] - s[i - k] > b)
            low = i - k + 1;
        int j = i - d;
        if (j >= 0)
        {
            while (l <= r && f[q[r]] - s[q[r]] <= f[j] - s[j])
                --r;
            q[++r] = j;
        }
        while (l <= r && q[l] < low)
            ++l;
        f[i] = f[i - 1];
        if (l <= r)
            f[i] = max(f[i], s[i] - c + f[q[l]] - s[q[l]]);
    }
    cout << f[n];
}
