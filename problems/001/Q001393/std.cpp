#include <bits/stdc++.h>
using namespace std;
int a[1000010], last[1000010];
int main()
{
    int n, cnt = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int r = n + 1;
    for (int i = n; i >= 1; --i)
    {
        if (last[a[i]])
            r = min(r, last[a[i]]);
        last[a[i]] = i;
        sum += min(r, n) - i + 1;
        if (r <= n)
            cnt++;
    }
    cout << sum << " " << cnt;
}
