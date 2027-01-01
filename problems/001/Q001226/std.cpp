#include <bits/stdc++.h>
using namespace std;
long long slack[200005], suf[200005];
int diff[200005];

int main()
{
    int n;
    cin >> n;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b;
        long long t;
        cin >> a >> b >> t;
        sum += a;
        slack[i] = t - sum;
        diff[i] = b - a;
    }
    suf[n + 1] = LLONG_MAX;
    for (int i = n; i >= 1; --i)
        suf[i] = min(slack[i], suf[i + 1]);
    int cnt = 0, first = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (diff[i] <= suf[i])
        {
            if (!cnt)
                first = i;
            ++cnt;
        }
        if (slack[i] < 0)
            break;
    }
    cout << cnt << ' ' << first;
}
