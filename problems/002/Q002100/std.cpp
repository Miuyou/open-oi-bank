#include <bits/stdc++.h>
using namespace std;
long long a[1000010];
int main()
{
    int n;
    long long s = 0, x = 0, y = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        s ^= a[i];
    }
    long long b = s & -s;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] & b)
            x ^= a[i];
        else
            y ^= a[i];
    }
    if (x > y)
        swap(x, y);
    cout << x << " " << y;
}
