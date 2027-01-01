#include <bits/stdc++.h>
using namespace std;
long long a[1000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + i; j <= n; j += i)
            a[j] -= a[i];
        printf("%lld%c", a[i], i == n ? '\n' : ' ');
    }
}
