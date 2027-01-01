#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
long long a[N], b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    int last = 0;
    long long cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = lower_bound(b + 1, b + m + 1, a[i]) - b;
        if (i > 1)
        {
            cnt += max(0, abs(x - last) - 1);
            sum += abs(a[i] - a[i - 1]);
        }
        last = x;
    }
    cout << cnt << " " << sum;
}
