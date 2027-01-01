#include <bits/stdc++.h>
using namespace std;
int a[6010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long high = 0, low = 0;
    for (int i = 2; i < n; ++i)
    {
        int l = 0, r = 0, x = 0, y = 0;
        for (int j = 1; j < i; ++j)
        {
            l += a[j] < a[i];
            x += a[j] > a[i];
        }
        for (int j = i + 1; j <= n; ++j)
        {
            r += a[j] < a[i];
            y += a[j] > a[i];
        }
        high += 1LL * l * r;
        low += 1LL * x * y;
    }
    cout << high << " " << low << "\n";
}
