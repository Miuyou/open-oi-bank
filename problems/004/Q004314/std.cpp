#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n, s = 0, cnt = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (a[i] % 2)
            s ^= i;
    }
    for (int i = 1; i <= n; ++i)
        if (a[i] && (i ^ s) < i)
        {
            ++cnt;
            sum += a[i];
        }
    cout << cnt << " " << sum;
}
