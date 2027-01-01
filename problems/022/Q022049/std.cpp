#include <bits/stdc++.h>
using namespace std;
void answer(long long s, long long t)
{
    if (!t)
    {
        cout << -1;
        return;
    }
    long long d = gcd(s, t);
    cout << s / d << " " << t / d;
}
const int N = 200010;
int a[N];
long long sum[N];
int main()
{
    int n, t;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    long long s = 0, c = 0;
    for (int j = 1; j <= n; ++j)
    {
        sum[j] = sum[j - 1] + a[j];
        int l = lower_bound(a + 1, a + j, t - a[j]) - a;
        c += j - l;
        s += 1LL * (j - l) * a[j] - (sum[j - 1] - sum[l - 1]);
    }
    answer(s, 2 * c);
}
