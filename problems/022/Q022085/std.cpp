#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long a[N], b[N], d[N], suf[N];
int main()
{
    int n;
    cin >> n;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        sum += a[i];
        d[i] = sum + b[i];
    }
    for (int i = n; i >= 1; --i)
        suf[i] = max(suf[i + 1], d[i]);
    long long best = 1LL << 60, pre = 0;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long t = max(a[i] + b[i], suf[i + 1]);
        if (i > 1)
            t = max(t, pre + a[i]);
        if (t < best)
        {
            best = t;
            cnt = 1;
        }
        else if (t == best)
            ++cnt;
        pre = max(pre, d[i]);
    }
    cout << best << " " << cnt;
}
