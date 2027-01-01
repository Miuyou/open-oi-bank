#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n;
    cin >> n;
    long long len = 0, cnt = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (i >= 3 && a[i] - a[i - 1] != a[i - 1] - a[i - 2])
            len = 2;
        else
            ++len;
        cnt += len;
        sum += len * (len + 1) / 2;
    }
    cout << cnt << " " << sum;
}
